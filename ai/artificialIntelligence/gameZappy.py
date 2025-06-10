import random
from enum import Enum
from collections import namedtuple
import numpy as np
import pygame

class Direction(Enum):
    RIGHT = 1
    LEFT = 2
    UP = 3

class ZappyGameIA:
    def __init__(self):
        self.vision : list = list()
        self.direction = Direction.LEFT
        self.inventory : dict = dict()
        self.food = 0
        self.level = 0
        self.score = 0
        self.posPlayer : tuple[int, int] = tuple()

    def getPushed(self):
        pass
    def getFood(self):
        if self.vision[0].split():
            return True

    def play_step(self, action):
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                pygame.quit()
                quit()
        # Move rn
        reward = 0
        isEnd = False
        if self.food == 0:
            isEnd = True
            reward = -10
            return reward, isEnd, self.score
        if self.getFood(self):
            reward = 10
            self.score += 1
        if self.getPushed():
            reward = -2
        return reward, isEnd, self.score

    def is_collision(self, pt=None):
        pass

    def _move(self, action):
        pass
