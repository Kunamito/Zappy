#!/bin/python3

from __future__ import annotations
import logging
from typing import Self
import unittest
import uuid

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


def assertNewPlayerGraphical(tester: TestServer, str, teamname):
    pInfo = str.split(" ")
    tester.assertEqual(pInfo[0], "pnw")
    try:
        uuid.UUID(pInfo[1])
    except:  # noqa: E722
        tester.fail("uuid not valid")
    try:
        int(pInfo[2])
    except:  # noqa: E722
        tester.fail("posX not valid")
    try:
        int(pInfo[3])
    except:  # noqa: E722
        tester.fail("posY not valid")
    tester.assertEqual("W", pInfo[4])
    lvl = -1
    try:
        lvl = int(pInfo[5])
    except:  # noqa: E722
        tester.fail("posY not valid")
    tester.assertEqual(lvl, 0)
    tester.assertEqual(pInfo[6], teamname)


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


class TestServer(unittest.TestCase):
    def test_connection(self):
        self.assertEqual(networkGraphic.receive().get(), "WELCOME")
        networkGraphic.addToSendQueue("GRAPHIC\n")
        networkGraphic.send()
        teamname = "test"
        teamname2 = "test2"

        assertNewPlayer(self, network, teamname)
        assertNewPlayer(self, network2, teamname2)
        queue = networkGraphic.receive()
        pInfo = queue.get()
        assertNewPlayerGraphical(self, pInfo, teamname)
        queue = networkGraphic.receive()
        pInfo = queue.get()
        assertNewPlayerGraphical(self, pInfo, teamname2)

    def test_look(self):
        def look():
            network.addToSendQueue("Look\n")
            network.send()
            str = network.receive().get()
            str = str.removeprefix("[")
            str = str.removesuffix("]")
            array = str.split(",")
            return array

        array = look()
        self.assertEqual(len(array), 4)
        frontTile = array[2]
        network.addToSendQueue("Forward\n")
        network.send()
        self.assertEqual(network.receive().get(), "ok")
        array = look()
        self.assertEqual(len(array), 4)
        self.assertEqual(array[0], "player" + frontTile)

    def test_map_size(self):
        networkGraphic.addToSendQueue("msz\n")
        networkGraphic.send()
        queue = networkGraphic.receive()
        res = queue.get().split(" ")
        self.assertEqual(res[0], "msz")
        self.assertEqual(res[1], "10")
        self.assertEqual(res[2], "10")


if __name__ == "__main__":
    unittest.main()
