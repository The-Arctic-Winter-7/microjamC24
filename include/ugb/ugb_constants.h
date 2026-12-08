#pragma once

#include <bn_display.h>
#include <bn_fixed.h>

namespace ugb {

    namespace constants {

        static constexpr int MAX_ENTITIES = 15;
        static constexpr int MAX_SCORE_CHARS = 24;
        static constexpr int MAX_CHARS = 24;

        static constexpr int MIN_Y = -bn::display::height() / 2;
        static constexpr int MAX_Y = bn::display::height() / 2;
        static constexpr int MIN_X = -bn::display::width() / 2;
        static constexpr int MAX_X = bn::display::width() / 2;
        
        // Things that can change with difficulty
        // Array values are in the order [easy, normal, hard]
        namespace difficulty {
            static constexpr int REQUIRED_SCORE[3] = {3, 5, 5};
            static constexpr int HOOK_SPAWNS[3] = {2, 4, 6};
            static constexpr bn::fixed HOOK_SPEED[3] = {1, 1.5, 2};
        }

        namespace spawn {
            static constexpr int MAX_ATTEMPTS = 20;
            static constexpr int MIN_DISTANCE = 16;
            static constexpr int PADDING = 8;
            static constexpr int PADDING_BOTTOM = PADDING + 6; // Some extra spacing so things don't spawn behind UI

            static constexpr int MIN_Y = constants::MIN_Y + PADDING;
            static constexpr int MAX_Y = constants::MAX_Y - PADDING_BOTTOM;
            static constexpr int MIN_X = constants::MIN_X + PADDING;
            static constexpr int MAX_X = constants::MAX_X - PADDING;

            static constexpr int PLAYER_LEFT_MARGIN = -25;
            static constexpr int PLAYER_RIGHT_MARGIN = 22;

            static constexpr int DEFAULT_X_RANGE[2] = {MIN_X, MAX_X};
            static constexpr int DEFAULT_Y_RANGE[2] = {MIN_Y, MAX_Y};

            // X/Y coordinate ranges for each quadrant of the screen (giving player and UI some room)
            // Top left, top right, bottom right, bottom left
            static constexpr int SCREEN_QUADRANTS[4][2][2] = {
                {
                    {MIN_X, PLAYER_LEFT_MARGIN},
                    {MIN_Y, 0}
                },
                {
                    {PLAYER_RIGHT_MARGIN, MAX_X},
                    {MIN_Y, 0}
                }, 
                {
                    {PLAYER_RIGHT_MARGIN, MAX_X},
                    {0, MAX_Y}
                },
                {
                    {MIN_X, PLAYER_LEFT_MARGIN},
                    {0, MAX_Y}
                }
            };
        }

        namespace score {
            // Score location
            static constexpr int SCORE_X = 70;
            static constexpr int SCORE_Y = -70;
        }

        namespace player {
            static constexpr int INITIAL_X = 0;
            static constexpr int INITIAL_Y = 0;
            static constexpr int SPEED = 2;
            static constexpr int ANIMATION_WAIT_FRAMES = 30; // Frames between sprite tile switches
        }

        namespace hook {
            static constexpr int MIN_Y = -64;
            static constexpr int MAX_Y = 64;
        }
        
    }

}