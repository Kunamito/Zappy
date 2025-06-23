#!/bin/python3

from __future__ import annotations
import logging
import time
from queue import Queue
from typing import Callable
import unittest
import uuid

from network.NetworkManager import NetworkManager
from network.Socket import Socket


currentPlayers = []
currentEggs = []
teamnames = ["test", "test2"]


def assertNewPlayer(strr: str) -> bool:
    pInfo = strr.split(" ")
    try:
        uuid.UUID(pInfo[1].split("#")[1], version=5)
        currentEggs.remove(pInfo[1])
    except ValueError:
        print("invalid id")
        return False
    return True


def assertNewEggReal(str: str) -> bool:
    pInfo = str.split(" ")
    try:
        uuid.UUID(pInfo[1].split("#")[1], version=5)
        currentEggs.append(pInfo[1])
    except ValueError:
        print("invalid id")
        return False
    try:
        uuid.UUID(pInfo[2].split("#")[1], version=5)
        currentPlayers.append(pInfo[1])
    except ValueError:
        if pInfo[2].split("#")[1] not in teamnames:
            print("invalid id")
            return False
    try:
        int(pInfo[3])
    except ValueError:
        print("invalid posX")
        return False
    try:
        int(pInfo[4])
    except ValueError:
        print("invalid posY")
        return False
    return True


def assertNewPlayerGraphical(str: str) -> bool:
    pInfo = str.split(" ")
    try:
        uuid.UUID(pInfo[1].split("#")[1], version=5)
        currentPlayers.append(pInfo[1])
    except ValueError:
        print("invalid id")
        return False
    try:
        int(pInfo[2])
    except ValueError:
        print("invalid posX")
        return False
    try:
        int(pInfo[3])
    except ValueError:
        print("invalid posY")
        return False
    if pInfo[4] != "W" and pInfo[4] != "E" and pInfo[4] != "N" and pInfo[4] != "S":
        print("invalid orientation", pInfo[4])
        return False
    try:
        int(pInfo[5])
    except ValueError:
        print("invalid level")
        return False
    return pInfo[6] in teamnames


def assertPlayerExist(n: str) -> bool:
    return n in currentPlayers


def assertIncantation(prout: str) -> bool:
    for p in prout.split(" ")[4:]:
        if assertPlayerExist(p):
            return False
    return (True,)


def endPlayer(prout: str) -> bool:
    if assertPlayerExist(prout.split(" ")[1]):
        currentPlayers.remove(prout.split(" ")[1])
        return True
    return False


def endEgg(prout: str) -> bool:
    if prout.split(" ")[1] in currentEggs:
        currentEggs.remove(prout.split(" ")[1])
        return True
    return False


def assertRessource(prout: str) -> bool:
    if prout.split(" ")[1] not in currentPlayers:
        return False
    try:
        if int(prout.split(" ")[2]) < 0 or int(prout.split(" ")[2]) > 7:
            return False
    except ValueError:
        return False
    return True


def assertIncantationEnd(prout: str) -> bool:
    pInfo = prout.split(" ")
    try:
        int(pInfo[1])
    except ValueError:
        print("invalid posX")
        return False
    try:
        int(pInfo[2])
    except ValueError:
        print("invalid posX")
        return False
    return pInfo[3] in ["ok", "ko"]


graphicTab: dict[str, Callable[[str], bool]] = {
    "msz": lambda prout: len(prout.split(" ")) == 3
    and len([x for x in prout.split(" ") if x.isdigit()]) == 2,
    "bct": lambda prout: len(prout.split(" ")) == 9
    and len([x for x in prout.split(" ") if x.isdigit()]) == 9,
    "tna": lambda prout: len(prout.split(" ")) == 1
    and len([x for x in prout.split(" ") if x == "test" or x == "test2"]) == 1,
    "pnw": assertNewPlayerGraphical,
    "ppo": lambda prout: assertPlayerExist(prout.split(" ")[1])
    and len(prout.split(" ")) == 4,
    "plv": lambda prout: assertPlayerExist(prout.split(" ")[1])
    and len(prout.split(" ")) == 3,
    "pin": lambda prout: assertPlayerExist(prout.split(" ")[1])
    and len(prout.split(" ")) == 11,
    "pex": endPlayer,
    "pdi": endPlayer,
    "pic": assertIncantation,
    "suc": lambda prout: False,
    "ebo": endEgg,
    "pgt": assertRessource,
    "pdr": assertRessource,
    "enw": assertNewEggReal,
    "pie": assertIncantationEnd,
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


networkGraphic: NetworkManager = loggin()

endtests: bool = False


class TestServer(unittest.TestCase):
    def test_zzzcommands(self):
        testedCommands = {}
        start = time.time()
        while time.time() - start < 6:
            queue: Queue[str] = networkGraphic.receive()
            while not queue.empty():
                response: str = queue.get()
                command = response.split(" ")[0]
                if graphicTab[command](response):
                    if command in testedCommands:
                        testedCommands[command] += 1
                    else:
                        testedCommands[command] = 1
                else:
                    self.fail("failed at " + response)
        print("tested commands:", testedCommands)


if __name__ == "__main__":
    networkGraphic.receive()
    networkGraphic.addToSendQueue("GRAPHIC\n")
    networkGraphic.send()

    networkGraphic.addToSendQueue("msz\n")
    networkGraphic.send()
    unittest.main()
