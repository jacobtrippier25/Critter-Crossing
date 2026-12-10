
#ifndef SFML_GAME_H
#define SFML_GAME_H

#include <SFML/Graphics.hpp>

class Game
{
 public:
  Game(sf::RenderWindow& window);
  ~Game();
  bool init();
  void update(float dt);
  void render();
  void mouseButtonPressed(const sf::Event::MouseButtonPressed* event);
  void mouseButtonReleased(const sf::Event::MouseButtonReleased* event);
  void keyPressed(const sf::Event::KeyPressed* event);
  void keyReleased(const sf::Event::KeyReleased* event);
  void newAnimal();
  void dragSprite(sf::Sprite* sprite);
  bool checkPassportStamp();
  void restartGame();

 private:
  sf::RenderWindow& window;
  
  enum class GameState {
	MENU,
	PLAYING,
	CORRECT,
	INCORRECT,
	FINISHED,
  };

  enum class Menu {
	PLAY,
	QUIT,
  };

  GameState game_state = GameState::MENU;
  Menu menu_selection = Menu::PLAY;

  // sprites and textures
  sf::Texture background_texture;
  sf::Sprite background;
  sf::Sprite* character;
  sf::Texture* characters = new sf::Texture[3];
  sf::Sprite* passport;
  sf::Texture* passports = new sf::Texture[3];
  sf::Sprite* dragged = nullptr;
  sf::Sprite* accept_button;
  sf::Texture accept_button_texture;
  sf::Sprite* reject_button;
  sf::Texture reject_button_texture;
  sf::Sprite* passport_result = nullptr;
  sf::Texture passport_result_texture;

  // text
  sf::Font font;
  sf::Text restart_text;
  sf::Text game_won_text;
  sf::Text game_lost_text;
  sf::Text play_text;
  sf::Text quit_text;
  sf::Text title_text;
  sf::Text lives_text;
  sf::Text correct_text;
  sf::Text incorrect_text;
  sf::Text continue_text;



  // variables
  int animal_index;
  int passport_index;
  int lives = 3;
  bool play_selected = true;
  bool should_accept = false;
  bool accept_pressed = false;
  bool reject_pressed = false;
  bool switched_buttons = false;
  bool game_over = false;
  bool game_won = false;
  sf::Vector2f drag_offset = sf::Vector2f(0, 0);
};

#endif // SFML_GAME_H
