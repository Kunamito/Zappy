#!/bin/python3

import logging
from time import sleep
import unittest
import uuid
from network.NetworkManager import NetworkManager
from network.Socket import Socket

def loggin() -> NetworkManager:
    def setupLogger() -> logging.Logger:
        logger = logging.getLogger("NetworkLogger")
        logger.setLevel(logging.DEBUG)
        fileHandler = logging.FileHandler("network.log")
        fileHandler.setFormatter(logging.Formatter('[%(asctime)s] [%(levelname)s] %(message)s'))
        logger.addHandler(fileHandler)
        return logger

    logger : logging.Logger = setupLogger()
    s = Socket(logger)
    s.connect("127.0.0.1", 4242)
    network = NetworkManager(s, logger)
    return network


network: NetworkManager = loggin();

class TestServer(unittest.TestCase):
    def test_connection(self):
        self.assertEqual(network.receive().get(), "WELCOME")
        network.addToSendQueue("test\n")
        network.send()
        queue = network.receive();
        try:
            uuid.UUID(queue.get())
        except:
            self.assertEqual("uuid not valid", "")
        self.assertEqual(queue.get(), "10 10")

    def test_look(self):
        network.addToSendQueue("Look\n")
        network.send()
        str = network.receive().get()


if __name__ == "__main__":
    unittest.main()
