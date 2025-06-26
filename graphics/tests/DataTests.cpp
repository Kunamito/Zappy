#include <gtest/gtest.h>

#include <sstream>

#include "Data/Map.hpp"
#include "Data/Player.hpp"
#include "Data/Ressources.hpp"

class RessourcesTest : public ::testing::Test {
   protected:
    Ressources resources;
};

TEST_F(RessourcesTest, DefaultConstructor) {
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::food), 0);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::linemate), 0);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::deraumere), 0);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::sibur), 0);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::mendiane), 0);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::phiras), 0);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::thystame), 0);
}

TEST_F(RessourcesTest, StreamConstructor) {
    std::stringstream ss("10 5 3 8 2 1 4");
    Ressources res(ss);

    EXPECT_EQ(res.getRessourceAmmount(Ressources::food), 10);
    EXPECT_EQ(res.getRessourceAmmount(Ressources::linemate), 5);
    EXPECT_EQ(res.getRessourceAmmount(Ressources::deraumere), 3);
    EXPECT_EQ(res.getRessourceAmmount(Ressources::sibur), 8);
    EXPECT_EQ(res.getRessourceAmmount(Ressources::mendiane), 2);
    EXPECT_EQ(res.getRessourceAmmount(Ressources::phiras), 1);
    EXPECT_EQ(res.getRessourceAmmount(Ressources::thystame), 4);
}

TEST_F(RessourcesTest, StreamConstructorThrowsOnInvalidInput) {
    std::stringstream ss("10 5 invalid 8 2 1 4");
    EXPECT_THROW(Ressources res(ss), SerializeException);
}

TEST_F(RessourcesTest, StreamConstructorThrowsOnIncompleteInput) {
    std::stringstream ss("10 5 3");
    EXPECT_THROW(Ressources res(ss), SerializeException);
}

TEST_F(RessourcesTest, OperatorIndex) {
    resources.setRessourceAmmount(Ressources::food, 10);
    EXPECT_EQ(resources[Ressources::food], 10);
}

TEST_F(RessourcesTest, SetRessourceAmmount) {
    resources.setRessourceAmmount(Ressources::food, 5);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::food), 5);

    resources.setRessourceAmmount(Ressources::food, 3);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::food), 8);

    resources.setRessourceAmmount(Ressources::food, -2);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::food), 6);
}

TEST_F(RessourcesTest, AllRessourceTypes) {
    resources.setRessourceAmmount(Ressources::linemate, 1);
    resources.setRessourceAmmount(Ressources::deraumere, 2);
    resources.setRessourceAmmount(Ressources::sibur, 3);
    resources.setRessourceAmmount(Ressources::mendiane, 4);
    resources.setRessourceAmmount(Ressources::phiras, 5);
    resources.setRessourceAmmount(Ressources::thystame, 6);

    EXPECT_EQ(resources.getRessourceAmmount(Ressources::linemate), 1);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::deraumere), 2);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::sibur), 3);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::mendiane), 4);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::phiras), 5);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::thystame), 6);
}

TEST_F(RessourcesTest, StaticNamesMap) {
    EXPECT_EQ(Ressources::names.at(Ressources::food), "food");
    EXPECT_EQ(Ressources::names.at(Ressources::linemate), "linemate");
    EXPECT_EQ(Ressources::names.at(Ressources::deraumere), "deraumere");
    EXPECT_EQ(Ressources::names.at(Ressources::sibur), "sibur");
    EXPECT_EQ(Ressources::names.at(Ressources::mendiane), "mendiane");
    EXPECT_EQ(Ressources::names.at(Ressources::phiras), "phiras");
    EXPECT_EQ(Ressources::names.at(Ressources::thystame), "thystame");
}

class PlayerTest : public ::testing::Test {
   protected:
    Player player;
};

TEST_F(PlayerTest, DefaultConstructor) {
    EXPECT_FALSE(player.isEncanting());
}

TEST_F(PlayerTest, StreamConstructorValid) {
    std::stringstream ss("10 20 N 5 TeamA");
    Player p(ss, "player1");

    EXPECT_EQ(p.getPosX(), 10);
    EXPECT_EQ(p.getPosY(), 20);
    EXPECT_EQ(p.getOrientation(), North);
    EXPECT_EQ(p.getOrientationStr(), "N");
    EXPECT_EQ(p.getLevel(), 5);
    EXPECT_EQ(p.getTeamName(), "TeamA");
    EXPECT_EQ(p.getId(), "player1");
}

TEST_F(PlayerTest, StreamConstructorAllOrientations) {
    std::stringstream ssN("10 20 N 5 TeamA");
    Player pN(ssN, "p1");
    EXPECT_EQ(pN.getOrientation(), North);
    EXPECT_EQ(pN.getOrientationStr(), "N");

    std::stringstream ssS("10 20 S 5 TeamA");
    Player pS(ssS, "p2");
    EXPECT_EQ(pS.getOrientation(), South);
    EXPECT_EQ(pS.getOrientationStr(), "S");

    std::stringstream ssE("10 20 E 5 TeamA");
    Player pE(ssE, "p3");
    EXPECT_EQ(pE.getOrientation(), East);
    EXPECT_EQ(pE.getOrientationStr(), "E");

    std::stringstream ssW("10 20 W 5 TeamA");
    Player pW(ssW, "p4");
    EXPECT_EQ(pW.getOrientation(), West);
    EXPECT_EQ(pW.getOrientationStr(), "W");
}

TEST_F(PlayerTest, StreamConstructorThrowsOnNegativePosition) {
    std::stringstream ss("-1 20 N 5 TeamA");
    EXPECT_THROW(Player p(ss, "player1"), SerializeException);

    std::stringstream ss2("10 -1 N 5 TeamA");
    EXPECT_THROW(Player p(ss2, "player1"), SerializeException);
}

TEST_F(PlayerTest, StreamConstructorThrowsOnInvalidOrientation) {
    std::stringstream ss("10 20 X 5 TeamA");
    EXPECT_THROW(Player p(ss, "player1"), SerializeException);
}

TEST_F(PlayerTest, StreamConstructorThrowsOnInvalidData) {
    std::stringstream ss("invalid 20 N 5 TeamA");
    EXPECT_THROW(Player p(ss, "player1"), SerializeException);

    std::stringstream ss2("10 20 N invalid TeamA");
    EXPECT_THROW(Player p(ss2, "player1"), SerializeException);
}

TEST_F(PlayerTest, StreamConstructorThrowsOnIncompleteData) {
    std::stringstream ss("10 20");
    EXPECT_THROW(Player p(ss, "player1"), SerializeException);
}

TEST_F(PlayerTest, SetPos) {
    player.setPos(15, 25);
    EXPECT_EQ(player.getPosX(), 15);
    EXPECT_EQ(player.getPosY(), 25);
}

TEST_F(PlayerTest, GetInventory) {
    Ressources inventory = player.getInventory();
    EXPECT_EQ(inventory.getRessourceAmmount(Ressources::food), 0);
}

class TileTest : public ::testing::Test {
   protected:
    Tile tile;
};

TEST_F(TileTest, GetRessources) {
    Ressources resources = tile.getRessources();
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::food), 0);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::linemate), 0);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::deraumere), 0);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::sibur), 0);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::mendiane), 0);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::phiras), 0);
    EXPECT_EQ(resources.getRessourceAmmount(Ressources::thystame), 0);
}

class OrientationTest : public ::testing::Test {};

TEST_F(OrientationTest, STR_ORIENT_Map) {
    EXPECT_EQ(STR_ORIENT.at("N"), North);
    EXPECT_EQ(STR_ORIENT.at("S"), South);
    EXPECT_EQ(STR_ORIENT.at("E"), East);
    EXPECT_EQ(STR_ORIENT.at("W"), West);
}

TEST_F(OrientationTest, ORIENT_STR_Map) {
    EXPECT_EQ(ORIENT_STR.at(North), "N");
    EXPECT_EQ(ORIENT_STR.at(South), "S");
    EXPECT_EQ(ORIENT_STR.at(East), "E");
    EXPECT_EQ(ORIENT_STR.at(West), "W");
}

TEST_F(OrientationTest, MapConsistency) {
    for (const auto& pair : STR_ORIENT) {
        EXPECT_EQ(ORIENT_STR.at(pair.second), pair.first);
    }
}

class IntegrationTest : public ::testing::Test {
   protected:
    void SetUp() override {
        std::stringstream ss("15 25 E 3 TeamBeta");
        player = std::make_unique<Player>(ss, "test_player");
    }

    std::unique_ptr<Player> player;
    Tile tile;
};

TEST_F(IntegrationTest, PlayerPositionAndTileInteraction) {
    EXPECT_EQ(player->getPosX(), 15);
    EXPECT_EQ(player->getPosY(), 25);
    EXPECT_EQ(player->getOrientation(), East);
    EXPECT_EQ(player->getLevel(), 3);
    EXPECT_EQ(player->getTeamName(), "TeamBeta");

    Ressources tileResources = tile.getRessources();
    Ressources playerInventory = player->getInventory();

    EXPECT_EQ(tileResources.getRessourceAmmount(Ressources::food), 0);
    EXPECT_EQ(playerInventory.getRessourceAmmount(Ressources::food), 0);
}

TEST_F(IntegrationTest, RessourcesManipulation) {
    Ressources resources;

    resources.setRessourceAmmount(Ressources::food, 10);
    resources.setRessourceAmmount(Ressources::linemate, 5);
    resources.setRessourceAmmount(Ressources::phiras, 2);

    EXPECT_EQ(resources[Ressources::food], 10);
    EXPECT_EQ(resources[Ressources::linemate], 5);
    EXPECT_EQ(resources[Ressources::phiras], 2);

    resources.setRessourceAmmount(Ressources::food, -3);
    EXPECT_EQ(resources[Ressources::food], 7);
}
