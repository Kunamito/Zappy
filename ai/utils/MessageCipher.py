##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## MessageCipher
##

from cryptography.fernet import Fernet

class MessageCipher:
    def __init__(self, key: bytes):
        self._fernet = Fernet(key)

    def encrypt(self, message: str) -> str:
        return self._fernet.encrypt(message.encode()).decode()

    def decrypt(self, encrypted_message: str) -> str:
        try:
            return self._fernet.decrypt(encrypted_message.encode()).decode()
        except Exception:
            return None
