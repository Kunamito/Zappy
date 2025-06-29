##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## BroadcastManager
##


from utils.MessageCipher import MessageCipher

class BroadcastManager():
    def __init__(self, uuid : str, teamName : str, key : int = 10):
        self._uuid : str = uuid
        self._teamName : str = teamName
        self._cipher : MessageCipher = MessageCipher(key)

    def makeMessage(self, content: str) -> str:
        fullMsg : str = f"{self._teamName}:{self._uuid}:{content}"
        return self._cipher.encrypt(fullMsg)

    def parseMessage(self, encrypted: str) -> str:
        decrypted : str = self._cipher.decrypt(encrypted)
        if decrypted is None or not decrypted.startswith(f"{self._teamName}:"):
            return None
        return decrypted[len(self._teamName) + 1:]
