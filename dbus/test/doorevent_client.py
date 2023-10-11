#!/usr/bin/env python

import argparse
import socket
import struct
import time
import json

from sys import stdout

def db_release_handler_(args):
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM, socket.IPPROTO_UDP)
    sock.setsockopt(socket.IPPROTO_IP, socket.IP_MULTICAST_TTL, 2)

    id = str("")

    value = dict()
    try:
        value['version'] = int(202012)
        value['id'] = "abcdefghijkl"
        value['timestamp'] = str(time.time())
        value['type'] = "button-release"
        value['payload'] = ""

        sock.sendto(json.dumps(value), (args.group, int(args.port)))

        time.sleep(0.5)
    except KeyboardInterrupt:
        pass

    sock.close()

def db_press_handler_(args):
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM, socket.IPPROTO_UDP)
    sock.setsockopt(socket.IPPROTO_IP, socket.IP_MULTICAST_TTL, 2)

    id = str("")

    value = dict()
    try:
        value['version'] = int(202012)
        value['id'] = "abcdefghijkl"
        value['timestamp'] = str(time.time())
        value['type'] = "button-pressed"
        value['payload'] = ""

        sock.sendto(json.dumps(value), (args.group, int(args.port)))

        time.sleep(0.5)
    except KeyboardInterrupt:
        pass

    sock.close()

def db_pressrelease_handler_(args):
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM, socket.IPPROTO_UDP)
    sock.setsockopt(socket.IPPROTO_IP, socket.IP_MULTICAST_TTL, 2)

    id = str("")

    value = dict()
    try:
        value['version'] = int(202012)
        value['id'] = "abcdefghijkl"
        value['timestamp'] = str(time.time())
        value['type'] = "button-pressed"
        value['payload'] = ""

        sock.sendto(json.dumps(value), (args.group, int(args.port)))

        time.sleep(2)
        value['timestamp'] = str(time.time())
        value['type'] = "button-release"
        sock.sendto(json.dumps(value), (args.group, int(args.port)))
        
    except KeyboardInterrupt:
        pass

    sock.close()

if __name__ == "__main__":
    argparser = argparse.ArgumentParser(description = "Send/Receive Fake Doorbell Events")
    argparser.add_argument('-g', '--group', help = "Specify the Multicast Group (IP address).", default = "224.0.55.55")
    argparser.add_argument('-p', '--port', help = "Specify the Multicast Port.", default = "9092")

    subparsers = argparser.add_subparsers()

    subparser = subparsers.add_parser('press-release', help = "Client - Event: Doorbell button press-release")
    subparser.set_defaults(func = db_pressrelease_handler_)

    subparser = subparsers.add_parser('press', help = "Client - Event: Doorbell button press")
    subparser.set_defaults(func = db_press_handler_)

    subparser = subparsers.add_parser('release', help = "Client - Event: Doorbell button release")
    subparser.set_defaults(func = db_release_handler_)

    args = argparser.parse_args()
    args.func(args)
