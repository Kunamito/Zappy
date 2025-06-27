##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## BroadcastManager
##


from utils.MessageCipher import MessageCipher

class BroadcastManager():
    def __init__(self, teamName : str, key : bytes = b"Nhj7Q9fqzXrj8rPGrOw9kEOO46mHrTWAc7WyVYB5ZX0="):
        self._teamName = teamName
        self._cipher = MessageCipher(key)

    def makeMessage(self, content: str) -> str:
        fullMsg = f"{self._teamName}:{content}"
        return self._cipher.encrypt(fullMsg)

    def parseMessage(self, encrypted: str) -> str:
        decrypted = self._cipher.decrypt(encrypted)
        if decrypted is None or not decrypted.startswith(f"{self._teamName}:"):
            return None
        return decrypted[len(self._teamName) + 1:]
