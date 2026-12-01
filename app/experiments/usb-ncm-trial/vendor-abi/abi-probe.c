#include <linux/etherdevice.h>
#include <linux/skbuff.h>
#include <linux/usb/composite.h>

#define MEMBER(type, field) \
	const char abi_##type##_##field[offsetof(struct type, field) + 1] = { 0 }
#define SIZE(type) \
	const char abi_sizeof_##type[sizeof(struct type) + 1] = { 0 }

MEMBER(sk_buff, next);
MEMBER(sk_buff, prev);
MEMBER(sk_buff, dev);
MEMBER(sk_buff, len);
MEMBER(sk_buff, data_len);
MEMBER(sk_buff, protocol);
MEMBER(sk_buff, destructor);
MEMBER(sk_buff, nfct);
MEMBER(sk_buff, tail);
MEMBER(sk_buff, end);
MEMBER(sk_buff, head);
MEMBER(sk_buff, data);
MEMBER(sk_buff, truesize);
MEMBER(sk_buff, users);
SIZE(sk_buff);
MEMBER(sk_buff_head, qlen);
MEMBER(sk_buff_head, lock);
SIZE(sk_buff_head);
MEMBER(net_device, name);
MEMBER(net_device, state);
MEMBER(net_device, stats);
MEMBER(net_device, netdev_ops);
MEMBER(net_device, ethtool_ops);
MEMBER(net_device, mtu);
MEMBER(net_device, type);
MEMBER(net_device, dev_addr);
MEMBER(net_device, _tx);
MEMBER(net_device, trans_start);
MEMBER(net_device, dev);
MEMBER(device, parent);
SIZE(net_device);
MEMBER(netdev_queue, state);
SIZE(netdev_queue);
MEMBER(net_device_ops, ndo_open);
MEMBER(net_device_ops, ndo_stop);
MEMBER(net_device_ops, ndo_start_xmit);
MEMBER(net_device_ops, ndo_set_mac_address);
MEMBER(net_device_ops, ndo_validate_addr);
MEMBER(net_device_ops, ndo_change_mtu);
MEMBER(usb_request, buf);
MEMBER(usb_request, length);
MEMBER(usb_request, complete);
MEMBER(usb_request, context);
MEMBER(usb_request, status);
MEMBER(usb_request, actual);
MEMBER(usb_ep, ops);
MEMBER(usb_ep, desc);
MEMBER(usb_ep_ops, queue);
MEMBER(usb_ep_ops, dequeue);
MEMBER(usb_function, bind);
MEMBER(usb_function, set_alt);
MEMBER(usb_function, disable);
MEMBER(usb_function, fi);
