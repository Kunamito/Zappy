#!/bin/python3

from __future__ import annotations
from ast import Dict
import logging
from queue import Empty, Queue
from typing import Self
from typing import Callable
import unittest
import uuid
import random
import time

from network.NetworkManager import NetworkManager
from network.Socket import Socket

def assertNewPlayerGraphical(str: str) -> bool:
    pInfo = str.split(" ")
    try:
        uuid.UUID(pInfo[0])
    except:  # noqa: E722
        return False
    try:
        int(pInfo[1])
    except:  # noqa: E722
        return False
    try:
        int(pInfo[2])
    except:  # noqa: E722
        return False
    if (pInfo[3] != "W" or pInfo[3] != "O" or pInfo[3] != "N" or pInfo[3] != "S"):
        return False
    try:
        int(pInfo[4])
    except:  # noqa: E722
        return False
    return (pInfo[5] == "test" or pInfo[5] == "test2")

graphicTab: dict[str, Callable[[str], bool]] = {
    "msz": lambda prout: len(prout.split(' ')) == 2 and len([x for x in prout.split(' ') if x.isdigit()]) == 2,
    "bct": lambda prout: len(prout.split(' ')) == 9 and len([x for x in prout.split(' ') if x.isdigit()]) == 9,
    "tna": lambda prout: len(prout.split(' ')) == 1 and len([x for x in prout.split(' ') if x == "test" or x == "test2"]) == 1,
    "pnw": lambda prout: assertNewPlayerGraphical(prout)
}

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

    def test_zzgraphic(self):
        time.sleep(0.1)
        queue: Queue[str] = networkGraphic.receive()
        while queue.empty() == False:
            if (response[3:] in )
            response: str = queue.get()
            response[3:]




if __name__ == "__main__":
    unittest.main()
