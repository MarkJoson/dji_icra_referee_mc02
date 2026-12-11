"""Exercise the MC02 API over TCP using only the Python standard library."""
import contextlib
import http.client
import json
import socket
import subprocess
import sys
import tempfile
import time


def request(port, path, method="GET", data=None, headers=None, expected=200):
    conn = http.client.HTTPConnection("127.0.0.1", port, timeout=3)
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
def run_server(fixture, paths, http, ws):
    with subprocess.Popen([*fixture, *paths, str(http), str(ws)]) as proc:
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
            summary = request(http, "/status/summary")
            assert summary["api_mode"]["service"] == 2
            assert len(request(http, "/modules/status")["modules"]) == 33
            assert request(http, "/armor/hits/recent") == {"hits": [], "total": 0}
            request(http, "/armor/hits/recent?limit=bad", expected=400)
            request(http, "/game/state", "PUT", {}, expected=405)
            request(http, "/game/hp", "PUT", {"extra": "a" * 9000}, expected=413)
            request(http, "/missing", expected=404)
            assert len(request(http, "/docs")["paths"]) == 12

            hp = request(http, "/game/state")["hp"]
            request(http, "/game/hp", "PUT", {"current": 10, "max": 1}, expected=400)
            assert request(http, "/game/state")["hp"] == hp
            assert request(http, "/game/hp", "PUT", {"current": 120, "max": 200})["hp"] == {
                "current": 120, "max": 200}
            headers = {"Idempotency-Key": "deduction-001"}
            damage = {"type": "armor", "value": 12.0, "source_id": 1}
            first = request(http, "/game/damage", "POST", damage, headers)
            assert first["hp_remaining"] == 108
            assert request(http, "/game/damage", "POST", damage, headers) == first
            request(http, "/game/damage", "POST", dict(damage, value=13), headers, 409)

            updated = request(http, "/config/robot", "PUT",
                              {"health": {"max_hp": 240}, "robot_id": 9})
            assert updated["applied"] == ["health"] and updated["pending_restart"] == ["robot_id"]
            config = request(http, "/config/robot")
            assert config["robot_id"] != 9 and config["pending_identity"] == {"robot_id": 9}
            assert config["health"]["max_hp"] == 240
            limit = request(http, "/shooter/limits", "PUT",
                            {"channel": 0, "heat_limit": 120})
            assert limit["limits"]["heat_threshold"] == 120
            request(http, "/config/robot", "PUT", {"armor": [{"index": 1, "angles": [1, 2, 3]}]})
            assert request(http, "/config/robot")["armor"][1]["angles"] == [1, 2, 3]

            request(http, "/lights/effect", "PUT", {"effect_bits": 0x800000, "action": "set"})
            assert request(http, "/lights/status")["effect_mask"] & 0x800000
            request(http, "/lights/effect", "PUT", {"effect_bits": 0x800000, "action": "clear"})
            request(http, "/lights/channel", "POST", {"channel": 0, "r": 12, "g": 34, "b": 56})
            time.sleep(0.05)
            assert request(http, "/lights/status")["channels"][0]["manual_color"] == {
                "r": 12, "g": 34, "b": 56}
            request(http, "/lights/channel", "POST", {"channel": 0, "action": "release"})
            assert request(http, "/lights/status")["channels"][0]["manual_color"] is None

            with ws_connect(ws) as (sock, stream):
                hello = json.loads(read_frame(stream)[1])
                assert hello["type"] == "hello"
                assert json.loads(read_frame(stream)[1])["type"] == "telemetry"
                response = request(http, "/game/work-mode", "PUT", {"mode": 2, "area": 0})
                assert response["area"] == 0 and response["work_mode"] == 2
                for _ in range(10):
                    event = json.loads(read_frame(stream)[1])
                    if event["type"] == "work_mode_changed":
                        assert event["data"]["source"] == "api"
                        assert event["session"] == hello["session"] and event["seq"] > hello["seq"]
                        break
                else:
                    raise AssertionError("missing mode change event")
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
        with run_server(fixture, paths, http, ws):
            config = request(http, "/config/robot")
            assert config["health"]["max_hp"] == 240
            request(http, "/config/robot", "PUT", config)
            assert config["robot_id"] == 9 and config["pending_identity"] == {}
            assert config["shooter"][0]["heat_limit"]["threshold"] == 120


if __name__ == "__main__":
    test(sys.argv[1:])
