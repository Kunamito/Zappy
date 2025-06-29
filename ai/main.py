#!/usr/bin/env python3
##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## main
##


import logging
import argparse
from AIBase import AIBase
import sys

from network.NetworkManager import NetworkManager, ServerDisconnectedError, NetworkError
from network.Socket import Socket

def setupLogger() -> logging.Logger:
    logger : logging.Logger = logging.getLogger("NetworkLogger")
    logger.setLevel(logging.DEBUG)
    fileHandler : logging.FileHandler = logging.FileHandler("network.log")
    fileHandler.setFormatter(logging.Formatter('[%(asctime)s] [%(levelname)s] %(message)s'))
    logger.addHandler(fileHandler)
    return logger

def parseArgument() -> argparse.Namespace:
        parser : argparse.ArgumentParser = argparse.ArgumentParser(add_help=False)
        parser.add_argument("-p", dest="port", required=True, type=int,
                            help="port number")
        parser.add_argument("-n", dest="name", required=True,
                            help="name of the team")
        parser.add_argument("-h", dest="machine", default="127.0.0.1",
                            help="name of the machine; localhost by default")
        parser.add_argument("--help", action="help",
                            help="help message")
        return parser.parse_args()

def main() -> None:
    try:
        try:
            args : argparse.Namespace = parseArgument()
        except SystemExit:
            sys.exit(84)
        logger : logging.Logger = setupLogger()
        s : Socket = Socket(logger)
        s.connect(args.machine, args.port)
        network : NetworkManager = NetworkManager(s, logger)

        ai :AIBase = AIBase(network, args.name, logger)

    except ServerDisconnectedError:
        print("Server close connection.")
    except NetworkError as e:
        print("Network error :", e)
        sys.exit(84)
    except Exception as e:
        print("Error occurred:", e)
        sys.exit(84)

if __name__ == '__main__':
    main()
