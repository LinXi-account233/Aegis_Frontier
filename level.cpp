#include "level.h"

void Level::Load(std::stringstream& ssteam)
{
    levelName = "Untitled";
    size = {13, 6};
    rect = {0, 150, 13 * 160, 6 * 130};
    SpwanPos = {0, 2};
    EndPos = {13, 3};
    paths = {
        {SpwanPos,
        {2, 2},
        {2, 4},
        {4, 4},
        {4, 1},
        {7, 1},
        {7, 2},
        {9, 2},
        {9, 3},
        EndPos}
    };
    levelHp = 50;
    initialGold = 20;
    waves = {
        {{
          {60,  "Mon1"},
          {360,  "Mon1"},
          {660,  "Mon1"},
          {960,  "Mon1"},
          {1260, "Mon1"}
        },
        1260
        },
        {{
                {180,  "Mon1"},
                {360,  "Mon1"},
                {540,  "Mon1"},
                {720,  "Mon1"},
                {900, "Mon1"}
            },
            900
        },
        {{
                {20,  "Mon1"},
                {100,  "Mon1"},
                {260,  "Mon1"},
                {480,  "Mon1"},
                {500, "Mon1"}
            },
            600
        },
        {{
                {20,  "Mon1"},
                {100,  "Mon1"},
                {260,  "Mon1"},
                {480,  "Mon1"},
                {500, "Mon1"}
            },
            600
        },
        {{
                {120,  "Mon1"},
                {240,  "Mon1"},
                {360,  "Mon1"},
                {480,  "Mon1"},
                {600, "Mon1"}
            },
            600
        },
        {{
                {60,  "Mon1"},
                {80,  "Mon1"},
                {100,  "Mon1"},
                {100, "Mon1"},

            },
            600
        }
    };
}
void LevelFactory::Initial()
{
    std::stringstream strstream;
    Level level;

    {
        level.Load(strstream);

        level.levelName = "map1";
        levels.push_back(level);
        {
            QImage image(std::string(":/test/image/" + level.levelName).c_str());
            LevelImageResources.emplace(level.levelName, image);
        }

        level.levelName = "map2";
        {
            level.size = {13, 6};
            level.rect = {0, 150, 13 * 160, 6 * 130};
            level.SpwanPos = {4, 0};
            level.EndPos = {11, 3};
            level.paths = {
                {level.SpwanPos,
                 {4, 2},
                 {2, 2},
                 {2, 4},
                 {7, 4},
                 {7, 1},
                 {9, 1},
                 {9, 3},
                 level.EndPos}
            };
            level.levelHp = 50;
            level.initialGold = 20;
            level.    waves = {
                {{
                        {60,  "Mon1"},
                        {360,  "Mon1"},
                        {660,  "Mon1"},
                        {960,  "Mon1"},
                        {1260, "Mon1"}
                    },
                    1260
                },
                {{
                        {180,  "Mon1"},
                        {360,  "Mon1"},
                        {540,  "Mon1"},
                        {720,  "Mon1"},
                        {900, "Mon1"}
                    },
                    900
                },
                {{
                        {20,  "Mon1"},
                        {100,  "Mon1"},
                        {260,  "Mon1"},
                        {480,  "Mon1"},
                        {500, "Mon1"}
                    },
                    600
                },
                {{
                        {20,  "Mon1"},
                        {100,  "Mon1"},
                        {260,  "Mon1"},
                        {480,  "Mon1"},
                        {500, "Mon1"}
                    },
                    600
                },
                {{
                        {120,  "Mon1"},
                        {240,  "Mon1"},
                        {360,  "Mon1"},
                        {480,  "Mon1"},
                        {600, "Mon1"}
                    },
                    600
                },
                {{
                        {60,  "Mon1"},
                        {80,  "Mon1"},
                        {100,  "Mon1"},
                        {100, "Mon1"},

                        {120,  "Mon1"},

                        {140,  "Mon1"},

                        {160,  "Mon1"},

                        {180,  "Mon1"},

                        {200, "Mon1"},

                        {220,  "Mon1"},

                        {240,  "Mon1"},

                        {260,  "Mon1"},

                        {280,  "Mon1"},

                        {300, "Mon1"}
                    },
                    600
                }
            };
        }
        levels.push_back(level);
        {
            QImage image(std::string(":/test/image/" + level.levelName).c_str());
            LevelImageResources.emplace(level.levelName, image);
        }
    }

}
void LevelFactory::Update()
{

}
