#!/bin/python3

from __future__ import annotations
import logging
from typing import Self
import unittest
import uuid
import random

from network.NetworkManager import NetworkManager
from network.Socket import Socket


def loggin() -> NetworkManager:
    def setupLogger() -> logging.Logger:
        logger = logging.getLogger("NetworkLogger")
        logger.setLevel(logging.DEBUG)
        fileHandler = logging.FileHandler("network.log")
        fileHandler.setFormatter(
            logging.Formatter("[%(asctime)s] [%(levelname)s] %(message)s")
        )
        logger.addHandler(fileHandler)
        return logger

    logger: logging.Logger = setupLogger()
    s = Socket(logger)
    s.connect("127.0.0.1", 4242)
    network = NetworkManager(s, logger)
    return network


network: NetworkManager = loggin()
network2: NetworkManager = loggin()
networkGraphic: NetworkManager = loggin()


# def assertNewPlayerGraphical(tester: TestServer, str, teamname):
#     pInfo = str.split(" ")
#     tester.assertEqual(pInfo[0], "pnw")
#     try:
#         uuid.UUID(pInfo[1])
#     except:  # noqa: E722
#         tester.fail("uuid not valid")
#     try:
#         int(pInfo[2])
#     except:  # noqa: E722
#         tester.fail("posX not valid")
#     try:
#         int(pInfo[3])
#     except:  # noqa: E722
#         tester.fail("posY not valid")
#     tester.assertEqual("W", pInfo[4])
#     lvl = -1
#     try:
#         lvl = int(pInfo[5])
#     except:  # noqa: E722
#         tester.fail("posY not valid")
#     tester.assertEqual(lvl, 0)
#     tester.assertEqual(pInfo[6], teamname)

    # def test_map_size(self):
    #     networkGraphic.addToSendQueue("msz\n")
    #     networkGraphic.send()
    #     queue = networkGraphic.receive()
    #     res = queue.get().split(" ")
    #     self.assertEqual(res[0], "msz")
    #     self.assertEqual(res[1], "10")
    #     self.assertEqual(res[2], "10")


def assertNewPlayer(tester, client, teamname):
    tester.assertEqual(client.receive().get(), "WELCOME")
    client.addToSendQueue(teamname + "\n")
    client.send()
    queue = client.receive()
    try:
        uuid.UUID(queue.get())
    except:  # noqa: E722
        tester.fail("uuid not valid")
    tester.assertEqual(queue.get(), "10 10")

def look(net: NetworkManager):
    net.addToSendQueue("Look\n")
    net.send()
    str = net.receive().get()
    str = str.removeprefix("[")
    str = str.removesuffix("]")
    array = str.split(",")
    return array

def inventory(net: NetworkManager):
    net.addToSendQueue("Inventory\n")
    net.send()
    str = net.receive().get()
    str = str.removeprefix("[")
    str = str.removesuffix("]")
    return {x.split(' ')[0]: int(x.split(' ')[1]) for x in str.split(", ")}



class TestServer(unittest.TestCase):
    def test_connection(self):
        teamname: str = "test"
        teamname2: str = "test2"

        assertNewPlayer(self, network, teamname)
        assertNewPlayer(self, network2, teamname2)

    def test_look(self):
        array = look(network)
        self.assertEqual(len(array), 4)
        frontTile = array[2]
        network.addToSendQueue("Forward\n")
        network.send()
        self.assertEqual(network.receive().get(), "ok")
        array = look(network)
        self.assertEqual(len(array), 4)
        self.assertEqual(array[0], "player" + frontTile)

    def test_directions(self):
        array = look(network)
        leftTile = array[1]
        rightTile = array[3]
        network.addToSendQueue("Forward\n")
        network.send()
        self.assertEqual(network.receive().get(), "ok")
        network.addToSendQueue("Left\n")
        network.send()
        self.assertEqual(network.receive().get(), "ok")
        network.addToSendQueue("Forward\n")
        network.send()
        self.assertEqual(network.receive().get(), "ok")
        array = look(network)
        self.assertEqual(array[0], "player" + leftTile)
        network.addToSendQueue("Right\nRight\nForward\nForward\n")
        network.send()
        for _ in range(4):
            self.assertEqual(network.receive().get(), "ok")
        array = look(network)
        self.assertEqual(array[0], "player" + rightTile)

    def test_inventory(self):
        inv = inventory(network)
        for key in inv:
            if key == "food":
                continue
            self.assertEqual(inv[key], 0)

    def test_take(self):
        while True:
            network.addToSendQueue("Take linemate\n")
            network.send()
            if (network.receive().get() == "ok"):
                self.assertEqual(inventory(network)["linemate"], 1)
                break
            else:
                network.addToSendQueue("Forward\n")
                network.send()
                self.assertEqual(network.receive().get(), "ok")
                if (random.random() % 5) == 0:
                    network.addToSendQueue("Forward\n")
                    network.send()
                    self.assertEqual(network.receive().get(), "ok")


    def test_zevo(self):
        network.addToSendQueue("Set linemate\nIncantation\n")
        network.send()
        self.assertEqual(network.receive().get(), "ok")
        self.assertEqual(network.receive().get(), "Elevation underway")
        self.assertEqual(network.receive().get(), "Current level: 2")
        self.assertEqual(len(look(network)), 9)

    def test_zzdeath(self):
        self.assertEqual(network.receive().get(), "dead")

if __name__ == "__main__":
    unittest.main()
