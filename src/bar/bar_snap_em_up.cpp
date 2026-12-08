#include "bar_snap_em_up.h"
#include "mj_game_list.h"

// Macros defined as constant variables for very specific coordinates of the screen
#define FLOOR (80 - 16)
#define CEILING (-72 - 8)

// Microjam credits to be displayed from this microgame
namespace
{
   constexpr bn::string_view code_credits[] = {"Esteban Brito", "Campbell Rex"};
   constexpr bn::string_view graphics_credits[] = {"Esteban Brito", "Campbell Rex"};
   constexpr bn::string_view sfx_credits[] = {"Luke.RUSTLTD"};
   constexpr bn::string_view music_credits[] = {"emanresU"};
}

// Macros used to add game to game list
MJ_GAME_LIST_ADD(bar::bar_snap_em_up) // The class of the game is used here
MJ_GAME_LIST_ADD_CODE_CREDITS(code_credits)
MJ_GAME_LIST_ADD_GRAPHICS_CREDITS(graphics_credits)
MJ_GAME_LIST_ADD_MUSIC_CREDITS(music_credits)
MJ_GAME_LIST_ADD_SFX_CREDITS(sfx_credits)

// Start of microgame
namespace bar
{
   // X position variables for both tracks
   // Used by player sprites, coin sprites, and button instruction sprites for horizontal alignment
   static constexpr bn::fixed position_left = -32;
   static constexpr bn::fixed position_right = 32;

   // Y position variables
   // Used by instruction sprites and krakaen sprite for vertical alignment
   static constexpr bn::fixed kraken_y_position = FLOOR - 15;
   static constexpr bn::fixed instruction_y_position = 35;

   // Defines attributes of player
   // player_position_y defines the vertical static position of both player sprites
   // player_size defines the pixel height and width of the player sprites
   static constexpr bn::fixed player_position_y = 20;
   static constexpr bn::size player_size = {16, 16};

   // Defines attributes of coins
   // coin_position_y defines the vertical position where coin sprites spawn in
   // coin_size defines the pixel height and width of the coin sprites
   static constexpr bn::fixed coin_position_y = CEILING;
   static constexpr bn::size coin_size = {8, 8};

   // Definition / constructor for the bar_snap_em_up class
   // All logic begins and ends within this declaration as the main executable when this game is called by mj_game
   // Non-primitive member data types are initialized in constructor definition
   // Note: rng is shared with all microgames
   bar_snap_em_up::bar_snap_em_up([[maybe_unused]] int completed_games, [[maybe_unused]] const mj::game_data &data)
       : mj::game("bar"),
         _player_arms(),
         _coins(),
         _background(bn::regular_bg_items::bar_ocean.create_bg()),
         _kraken(bn::sprite_items::bar_kraken.create_sprite(0, kraken_y_position)),
         _lb(bn::sprite_items::bar_lb.create_sprite(position_left, instruction_y_position)),
         _rb(bn::sprite_items::bar_rb.create_sprite(position_right, instruction_y_position)),
         _rng(data.random),
         _kraken_animation(bn::create_sprite_animate_action_forever(_kraken, 10, bn::sprite_items::bar_kraken.tiles_item(), 0, 1, 2, 1, 0)),
         _coin_hit_count(0),
         _coin_target_reached(false),
         _game_timer(0),
         _animation_timer(0),
         _completed_games_global(completed_games)
   {
      // Two player sprites are created and placed inside a vector
      // Using a vector opens up the possibility of adding more sprites in the future for
      // increased difficulty.
      _player_arms.push_back(bar_player(position_left, player_position_y, player_size));
      _player_arms.push_back(bar_player(position_right, player_position_y, player_size));

      // The first coin spirte is created here and pushed into a vector
      bar_spawn_coin(_coins, position_left, coin_position_y, _recommended_coin_speed(recommended_difficulty_level(completed_games, data)), coin_size);

      // Background Music jingle that plays on start
      play_sound(bn::sound_items::bar_curious_theme, completed_games, data);
   }

   // Title of the microgame that is displayed when this microgame begins
   bn::string<16> bar_snap_em_up::title() const
   {
      return "Snap Em Up!";
   }

   // The max length of the microgame in frames
   // 300 frames is around 5 seconds long
   int bar_snap_em_up::total_frames() const
   {
      return 300;
   }

   // Takes a passed difficulty enum value and adjusts the speed of a coin's vertical speed
   // depending on said difficulty
   bn::fixed bar_snap_em_up::_recommended_coin_speed(mj::difficulty_level difficulty)
   {
      if (difficulty == mj::difficulty_level::EASY)
      {
         return 1.2;
      }
      else if (difficulty == mj::difficulty_level::NORMAL)
      {
         return 1.8;
      }
      else if (difficulty == mj::difficulty_level::HARD)
      {
         return 2.4;
      }
      return 1;
   }

   // Takes a passed difficulty enum value and adjusts the spawn rate of coins
   // depending on said difficulty
   bn::fixed bar_snap_em_up::_recommended_spawn_speed(mj::difficulty_level difficulty)
   {
      if (difficulty == mj::difficulty_level::EASY)
      {
         return 17;
      }
      else if (difficulty == mj::difficulty_level::NORMAL)
      {
         return 15;
      }
      return 18;
   }

   // Takes a passed difficulty enum value and adjusts the target count of collected coins
   // needed to claim victory depending on said difficulty.
   // This ends the game early.
   int bar_snap_em_up::_recommended_target_count(mj::difficulty_level difficulty)
   {
      if (difficulty == mj::difficulty_level::EASY)
      {
         return 4;
      }
      else if (difficulty == mj::difficulty_level::NORMAL)
      {
         return 7;
      }
      return 10;
   }

   // The main method where the microgame's logic lives
   mj::game_result bar_snap_em_up::play([[maybe_unused]] const mj::game_data &data)
   {
      _kraken_animation.update(); // Updates the animation frames of the kraken sprite

      // Loops through coin vector
      for (bar_coin &coin : _coins)
      {
         coin.update(); // Every coin in the vector gets updated

         // Because player sprites need to listen for coins intersecting with them,
         // player sprites must be updated for every coin each game cycle
         _player_arms[0].update_lower_left(coin);
         _player_arms[1].update_lower_right(coin);
      }

      // Loops through player sprites.
      for (bar_player &player : _player_arms)
      {
         // If a player sprite has detected an intersecting coin and the player themselves have
         // pressed the correct button, player sprite animation plays
         if (player.is_hit())
         {
            player.update_animation();
            _animation_timer++;
         }

         // Player animation is 9 frames long. When 9 frames has passed,
         // we stop updating the player sprite's animation frames.
         if (_animation_timer >= 9)
         {
            player.set_hit(false);
            _animation_timer = 0;
         }
      }

      // Loops through all coin sprites in the vector, starting with the end of the vector
      // to avoid indexing conflicts when removing sprites
      for (int i = _coins.size() - 1; i >= 0; i--)
      {
         // Erases coins that have been collected by player sprite
         if (_coins[i].is_collided())
         {
            _coins.erase(_coins.begin() + i); // Deletes sprite from vector regardless of position
            _coin_hit_count++;

            // Chooses a random number between 1 and 10
            // Preferred over if-else statements for performance
            switch (_rng.get_unbiased_int(1, 11))
            {
            case 1:
               bn::sound_items::bar_coin_1.play(0.5);
               break;
            case 2:
               bn::sound_items::bar_coin_2.play(0.5);
               break;
            case 3:
               bn::sound_items::bar_coin_3.play(0.5);
               break;
            case 4:
               bn::sound_items::bar_coin_4.play(0.5);
               break;
            case 5:
               bn::sound_items::bar_coin_5.play(0.5);
               break;
            case 6:
               bn::sound_items::bar_coin_6.play(0.5);
               break;
            case 7:
               bn::sound_items::bar_coin_7.play(0.5);
               break;
            case 8:
               bn::sound_items::bar_coin_8.play(0.5);
               break;
            case 9:
               bn::sound_items::bar_coin_9.play(0.5);
               break;
            case 10:
            default:
               bn::sound_items::bar_coin_10.play(0.5);
               break;
            }
            _rng.update();
         }
         // Or, erases sprites then they hit the floor
         if (_coins[i].get_sprite().y() >= FLOOR)
         {
            _coins.erase(_coins.begin() + i);
         }
      }

      // If game timer has hit the spawn rate for the current difficulty, spawn a coin and
      // reset the timer for the next one
      if (_game_timer >= _recommended_spawn_speed(recommended_difficulty_level(_completed_games_global, data)))
      {
         // Spawn Rate Logic
         // Random position ensures no two instances of the microgame are the same
         bn::fixed random_pos;
         _game_timer = 0;

         // Uses special random number generator created by mj_game and uses butano to generate a
         // random boolean value to either spawn a coin on the left track or the right track
         if (_rng.get_bool())
            random_pos = position_left;
         else
            random_pos = position_right;

         // Spawns a new coin in the position generated by rng boolean value and pushes it to vector.
         bar_spawn_coin(_coins, random_pos, coin_position_y, _recommended_coin_speed(recommended_difficulty_level(_completed_games_global, data)), coin_size);
      }

      if (_coin_hit_count == _recommended_target_count(recommended_difficulty_level(_completed_games_global, data)))
         _coin_target_reached = true;

      _game_timer++;
      mj::game_result result(victory(), false);
      return result;
   }

   bool bar_snap_em_up::victory() const
   {
      return _coin_target_reached;
   }

   void bar_snap_em_up::fade_in([[maybe_unused]] const mj::game_data &data)
   {
   }

   void bar_snap_em_up::fade_out([[maybe_unused]] const mj::game_data &data)
   {
      _coins.clear();
   }
}