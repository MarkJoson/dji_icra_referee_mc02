#!/bin/sh

killall -q  wpa_supplicant
killall -q  udhcpc
killall -q  hostapd
killall -q  udhcpd
killall -q  wifiapp
killall -q  nart.out

rmmod ath6kl_usb
rmmod ath9k
rmmod ath9k_common
rmmod ath9k_hw
rmmod ath
rmmod mac80211
rmmod cfg80211
rmmod compat

insmod /art/art.ko
sleep 2 
/art/nart.out -console &
