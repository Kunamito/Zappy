##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## MessageCipher
##

class MessageCipher:
    def __init__(self, key : int):
        self._key = key

    def encrypt(self, message: str) -> str:
        if message is None:
            return None
        encryptionMessage : str = ""
        for char in message:
            if char.isalpha() and char.isascii():
                base = ord('A') if char.isupper() else ord('a')
                encryptionMessage += chr((ord(char) - base + self._key) % 26 + base)
            else:
                encryptionMessage += char
        return encryptionMessage

    def decrypt(self, encryptedMessage: str) -> str:
        if encryptedMessage is None:
            return None
        decryptedMessage : str = ""
        for char in encryptedMessage:
            if char.isalpha() and char.isascii():
                base = ord('A') if char.isupper() else ord('a')
                decryptedMessage += chr((ord(char) - base - self._key) % 26 + base)
            else:
                decryptedMessage += char
        return decryptedMessage
