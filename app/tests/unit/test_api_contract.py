"""Exercise the MC02 API over TCP using only the Python standard library."""
import contextlib
import http.client
import json
import os
from pathlib import Path
import socket
import subprocess
import sys
import tempfile
import time


def request(port, path, method="GET", data=None, headers=None, expected=200,
            host="127.0.0.1"):
    conn = http.client.HTTPConnection(host, port, timeout=3)
    with contextlib.closing(conn):
        request_headers = {"Content-Type": "application/json"}
        request_headers.update(headers or {})
        conn.request(method, "/api/v1" + path,
                     None if data is None else json.dumps(data), request_headers)
        response = conn.getresponse()
        body = json.loads(response.read())
        assert response.status == expected, (path, response.status, body)
        assert response.getheader("X-API-Version") == "1.0.0", path
        return body


def reserve_port():
    with socket.socket() as sock:
        sock.bind(("127.0.0.1", 0))
        return sock.getsockname()[1]


def read_frame(stream):
    first, second = stream.read(2)
    length = second & 127
    if length >= 126:
        length = int.from_bytes(stream.read(2 if length == 126 else 8), "big")
    return first & 15, stream.read(length)


@contextlib.contextmanager
def ws_connect(port, expected=101):
    with socket.create_connection(("127.0.0.1", port), timeout=3) as sock:
        sock.sendall(b"GET /api/v1/ws HTTP/1.1\r\nHost: localhost\r\n"
                     b"Upgrade: websocket\r\nConnection: Upgrade\r\n"
                     b"Sec-WebSocket-Version: 13\r\n"
                     b"Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n\r\n")
        with sock.makefile("rb") as stream:
            assert int(stream.readline().split()[1]) == expected
            for line in stream:
                if line == b"\r\n":
                    break
            yield sock, stream


@contextlib.contextmanager
def run_server(fixture, paths, http, ws, **environment):
    with subprocess.Popen([*fixture, *paths, str(http), str(ws)],
                          env=os.environ | environment) as proc:
        try:
            for _ in range(100):
                assert proc.poll() is None, proc.returncode
                try:
                    request(http, "/status/summary")
                except OSError:
                    time.sleep(0.02)
                else:
                    break
            else:
                raise AssertionError("API server did not start")
            yield
        finally:
            proc.terminate()
            assert proc.wait(timeout=5) == 0


def test(fixture):
    http, ws = reserve_port(), reserve_port()
    while http == ws:
        ws = reserve_port()
    with tempfile.TemporaryDirectory(prefix="mc02-api-test-") as tmp:
        paths = (tmp + "/param.dat", tmp + "/loader_param")
        # A conflict on the second listener must release the first listener.
        with socket.socket() as conflict:
            conflict.bind(("127.0.0.1", ws))
            conflict.listen()
            proc = subprocess.run([*fixture, *paths, str(http), str(ws)], timeout=5)
            assert proc.returncode == 3
        with run_server(fixture, paths, http, ws):
            summary = request(http, "/status/summary", host="127.0.0.2")
            assert summary["api_mode"]["enabled"] and summary["work_mode"] == 1
            assert summary["api_mode"]["service"] == 2
            assert summary["api_mode"]["address"] == ""
            modules = request(http, "/modules/status")
            assert len(modules["modules"]) == modules["summary"]["total"] == 33
            online = sum(module["online"] for module in modules["modules"])
            assert online == modules["summary"]["online"] == 0
            assert summary["modules_online"] == summary["modules"]["online"] == online
            assert modules["modules"][15]["in_use"]
            assert request(http, "/armor/hits/recent") == {"hits": [], "total": 0}
            request(http, "/armor/hits/recent?limit=bad", expected=400)
            request(http, "/game/state", "PUT", {}, expected=405)
            request(http, "/game/hp", "PUT", {"extra": "a" * 9000}, expected=413)
            request(http, "/missing", expected=404)
            assert len(request(http, "/docs")["paths"]) == 12

            hp = request(http, "/game/state")["hp"]
            persisted = Path(paths[0]).read_bytes()
            request(http, "/game/hp", "PUT", {"current": 10, "max": 1}, expected=400)
            assert request(http, "/game/state")["hp"] == hp
            assert request(http, "/game/hp", "PUT", {"current": 120, "max": 200},
                           {"Content-Type": "application/json ; charset=utf-8"})["hp"] == {
                "current": 120, "max": 200}
            assert Path(paths[0]).read_bytes() == persisted
            headers = {"Idempotency-Key": "deduction-001"}
            damage = {"type": "armor", "value": 12.0, "source_id": 1}
            first = request(http, "/game/damage", "POST", damage, headers)
            assert first["hp_remaining"] == 108
            assert request(http, "/game/damage", "POST", damage, headers) == first
            request(http, "/game/damage", "POST", dict(damage, value=13), headers, 409)
            assert request(http, "/game/damage", "POST", damage)["hp_remaining"] == 96
            assert request(http, "/game/damage", "POST", damage)["hp_remaining"] == 84

            updated = request(http, "/config/robot", "PUT",
                              {"health": {"max_hp": 240}, "robot_id": 9})
            assert updated["applied"] == ["health"] and updated["pending_restart"] == ["robot_id"]
            config = request(http, "/config/robot")
            assert config["robot_id"] != 9 and config["pending_identity"] == {"robot_id": 9}
            assert config["health"]["max_hp"] == 240
            assert request(http, "/game/state")["shooter"][0]["heat"] == 25
            limit = request(http, "/shooter/limits", "PUT",
                            {"channel": 0, "heat_limit": 120})
            assert limit["limits"]["heat_threshold"] == 120
            assert request(http, "/game/state")["shooter"][0]["heat"] == 0
            color = (config["robot_color"] + 1) % 3
            updated = request(http, "/config/robot", "PUT", {"robot_color": color})
            assert updated["applied"] == ["robot_color"]
            request(http, "/config/robot", "PUT", {"armor": [{"index": 1, "angles": [1, 2, 3]}]})
            assert request(http, "/config/robot")["armor"][1]["angles"] == [1, 2, 3]

            request(http, "/lights/effect", "PUT", {"effect_bits": 0x800000, "action": "set"})
            assert request(http, "/lights/status")["effect_mask"] & 0x800000
            for channel in (0, 1):
                request(http, "/lights/channel", "POST",
                        {"channel": channel, "r": 12, "g": 34, "b": 56})
            time.sleep(0.05)
            channels = request(http, "/lights/status")["channels"]
            for channel in (0, 1):
                assert channels[channel]["manual_dispatched"]
                assert channels[channel]["source"] == "manual"
                assert channels[channel]["manual_color"] == {"r": 12, "g": 34, "b": 56}
            request(http, "/lights/channel", "POST", {"channel": 0, "action": "release"})
            assert request(http, "/lights/status")["channels"][0]["manual_color"] is None

            with ws_connect(ws) as (sock, stream):
                hello = json.loads(read_frame(stream)[1])
                assert hello["type"] == "hello" and "session" not in hello
                telemetry = json.loads(read_frame(stream)[1])
                assert telemetry["type"] == "telemetry" and "session" not in telemetry
                assert telemetry["data"]["modules_online"] == online
                response = request(http, "/game/work-mode", "PUT", {"mode": 2, "area": 0})
                assert response["area"] == 0 and response["work_mode"] == 2
                for _ in range(10):
                    event = json.loads(read_frame(stream)[1])
                    if event["type"] == "work_mode_changed":
                        assert event["data"]["source"] == "api"
                        assert "session" not in event and event["seq"] > hello["seq"]
                        break
                else:
                    raise AssertionError("missing mode change event")
                summary = request(http, "/status/summary")
                assert summary["work_mode"] == 2 and summary["api_mode"]["enabled"]
                assert request(http, "/game/work-mode", "PUT", {"mode": 1})["work_mode"] == 1
                sock.sendall(bytes.fromhex("898001020304"))
                for _ in range(10):
                    if read_frame(stream)[0] == 10:
                        break
                else:
                    raise AssertionError("missing Pong")
            with contextlib.ExitStack() as stack:
                subscribers = [stack.enter_context(ws_connect(ws))[1] for _ in range(10)]
                with ws_connect(ws, expected=503):
                    pass
                assert request(http, "/status/summary")["api_mode"]["ws_clients"] == 10
                for subscriber in subscribers:
                    assert json.loads(read_frame(subscriber)[1])["type"] == "hello"
                    assert json.loads(read_frame(subscriber)[1])["type"] == "telemetry"
        with run_server(fixture, paths, http, ws, MC02_TEST_USB_UP="1"):
            for endpoint in ("/status/summary", "/game/state"):
                assert request(http, endpoint)["api_mode"]["address"] == "192.168.77.1"
            with ws_connect(ws) as (_, stream):
                assert json.loads(read_frame(stream)[1])["type"] == "hello"
                telemetry = json.loads(read_frame(stream)[1])
                assert telemetry["type"] == "telemetry"
                assert telemetry["data"]["api_mode"]["address"] == "192.168.77.1"
            config = request(http, "/config/robot")
            assert config["health"]["max_hp"] == 240
            request(http, "/config/robot", "PUT", config)
            assert config["robot_id"] == 9 and config["pending_identity"] == {}
            assert config["shooter"][0]["heat_limit"]["threshold"] == 120
            for robot_type in (6, 7, 8):
                staged = request(http, "/config/robot", "PUT", {"robot_type": robot_type})
                assert "robot_type" in staged["pending_restart"]
        with run_server(fixture, paths, http, ws, MC02_TEST_BIND="127.0.0.1",
                        MC02_TEST_VOLATILE="1"):
            assert request(http, "/config/robot")["robot_type"] == 8
            with socket.socket() as sock:
                assert sock.connect_ex(("127.0.0.2", http)) != 0
            assert request(http, "/game/hp", "PUT", {"max": 1})["hp"] == {
                "current": 1, "max": 1}


if __name__ == "__main__":
    test(sys.argv[1:])
