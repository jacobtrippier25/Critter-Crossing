
#include "Game.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
	: window(game_window),
  background(background_texture), 
  game_won_text(font), 
  game_lost_text(font), 
  restart_text(font), 
  play_text(font), 
  quit_text(font), 
  title_text(font),
  lives_text(font),
  correct_text(font),
  incorrect_text(font),
  continue_text(font)
{
  srand(time(NULL)); //seeds random number generator with the current time
}

Game::~Game()
{
  delete[] characters;
  delete[] passports;
  delete character;
  delete passport;
  delete accept_button;
  delete reject_button;
}

// We call this once after the game class is instantiated
bool Game::init()
{
  // initialise background
  if (!background_texture.loadFromFile("../Data/Images/WhackaMole Worksheet/background.png"))
  {
	std::cout << "Failed to load background\n";
	return false;
  }
  background = sf::Sprite(background_texture);

  // initialising sprites
  std::string animals[3] = { "elephant", "moose", "penguin" };
  for (int i = 0; i < 3; i++)
  {
	if (!characters[i].loadFromFile("../Data/Images/Critter Crossing/" + animals[i] + ".png"))
	{
	  std::cout << "Failed to load character texture " << i << std::endl;
	  return false;
	}

	if (!passports[i].loadFromFile("../Data/Images/Critter Crossing/" + animals[i] + " passport.png"))
	{
	  std::cout << "Failed to load passport texture " << i << std::endl;
	  return false;
	}
  }
  character = new sf::Sprite(characters[0]);
  passport = new sf::Sprite(passports[0]);
  newAnimal();

  if (!accept_button_texture.loadFromFile("../Data/Images/Critter Crossing/accept button.png"))
  {
	std::cout << "Failed to load accept button\n";
	return false;
  }
  accept_button = new sf::Sprite(accept_button_texture);
  accept_button->setScale({ 0.75, 0.75 });
  accept_button->setPosition(sf::Vector2f(
	window.getSize().x - accept_button->getGlobalBounds().size.x - 20,
	window.getSize().y - accept_button->getGlobalBounds().size.y - 150));

  if (!reject_button_texture.loadFromFile("../Data/Images/Critter Crossing/reject button.png"))
  {
	std::cout << "Failed to load reject button\n";
	return false;
  }
  reject_button = new sf::Sprite(reject_button_texture);
  reject_button->setScale({ 0.75, 0.75 });
  reject_button->setPosition(sf::Vector2f(
	window.getSize().x - reject_button->getGlobalBounds().size.x - 20,
	window.getSize().y - reject_button->getGlobalBounds().size.y - 20));

  if (!passport_result_texture.loadFromFile("../Data/Images/Critter Crossing/accept.png"))
  {
	std::cout << "Failed to load passport accepted\n";
	return false;
  }
  passport_result = new sf::Sprite(passport_result_texture);
  passport_result->setScale({ 1, 1 });

  // initialise text
  if (!font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf"))
  {
	std::cout << "Failed to load font\n";
	return false;
  }
  play_text.setString("> Play <");
  play_text.setCharacterSize(200);
  play_text.setScale({ 0.15, 0.15 });
  play_text.setFillColor(sf::Color::White);
  play_text.setPosition(sf::Vector2f(
	window.getSize().x / 4.0f - play_text.getGlobalBounds().size.x / 2.0f,
	window.getSize().y * 0.75f - play_text.getGlobalBounds().size.y / 2.0f));

  quit_text.setString("Quit");
  quit_text.setCharacterSize(200);
  quit_text.setScale({ 0.15, 0.15 });
  quit_text.setFillColor(sf::Color::White);
  quit_text.setPosition(sf::Vector2f(
	window.getSize().x * 3.0f / 4.0f - quit_text.getGlobalBounds().size.x / 2.0f,
	window.getSize().y * 0.75f - quit_text.getGlobalBounds().size.y / 2.0f));

  title_text.setString("Critter Crossing");
  title_text.setCharacterSize(200);
  title_text.setScale({ 0.5, 0.5 });
  title_text.setFillColor(sf::Color::Yellow);
  title_text.setPosition(sf::Vector2f(
	window.getSize().x / 2.0f - title_text.getGlobalBounds().size.x / 2.0f,
	window.getSize().y / 2.5f - title_text.getGlobalBounds().size.y / 2.0f));

  restart_text.setString("Press R to restart");
  restart_text.setCharacterSize(200);
  restart_text.setScale({ 0.15, 0.15 });
  restart_text.setFillColor(sf::Color::White);
  restart_text.setPosition(sf::Vector2f(
	window.getSize().x / 2.0f - restart_text.getGlobalBounds().size.x / 2.0f,
	window.getSize().y * 0.75f - restart_text.getGlobalBounds().size.y / 2.0f));

  game_won_text.setString("You Win!");
  game_won_text.setCharacterSize(200);
  game_won_text.setScale({ 0.4, 0.4 });
  game_won_text.setFillColor(sf::Color::Green);
  game_won_text.setPosition(sf::Vector2f(
	window.getSize().x / 2.0f - game_won_text.getGlobalBounds().size.x / 2.0f,
	window.getSize().y / 2.5f - game_won_text.getGlobalBounds().size.y / 2.0f));

  game_lost_text.setString("You Lose!");
  game_lost_text.setCharacterSize(200);
  game_lost_text.setScale({ 0.4, 0.4 });
  game_lost_text.setFillColor(sf::Color::Red);
  game_lost_text.setPosition(sf::Vector2f(
	window.getSize().x / 2.0f - game_lost_text.getGlobalBounds().size.x / 2.0f,
	window.getSize().y / 2.5f - game_lost_text.getGlobalBounds().size.y / 2.0f));

  correct_text.setString("Correct!");
  correct_text.setCharacterSize(200);
  correct_text.setScale({ 0.4, 0.4 });
  correct_text.setFillColor(sf::Color::Green);
  correct_text.setPosition(sf::Vector2f(
	window.getSize().x / 2.0f - correct_text.getGlobalBounds().size.x / 2.0f,
	window.getSize().y / 2.5f - correct_text.getGlobalBounds().size.y / 2.0f));

  incorrect_text.setString("Incorrect!");
  incorrect_text.setCharacterSize(200);
  incorrect_text.setScale({ 0.4, 0.4 });
  incorrect_text.setFillColor(sf::Color::Red);
  incorrect_text.setPosition(sf::Vector2f(
	window.getSize().x / 2.0f - incorrect_text.getGlobalBounds().size.x / 2.0f,
	window.getSize().y / 2.5f - incorrect_text.getGlobalBounds().size.y / 2.0f));

  continue_text.setString("Press Enter to continue");
  continue_text.setCharacterSize(200);
  continue_text.setScale({ 0.15, 0.15 });
  continue_text.setFillColor(sf::Color::White);
  continue_text.setPosition(sf::Vector2f(
	window.getSize().x / 2.0f - continue_text.getGlobalBounds().size.x / 2.0f,
	window.getSize().y * 0.75f - continue_text.getGlobalBounds().size.y / 2.0f));

  lives_text.setString("Lives: " + std::to_string(lives));
  lives_text.setCharacterSize(200);
  lives_text.setScale({ 0.2, 0.2 });
  lives_text.setFillColor(sf::Color::Red);
  lives_text.setPosition(sf::Vector2f(
	window.getSize().x / 2.0f - lives_text.getGlobalBounds().size.x / 2.0f,
	window.getSize().y * 0.1f - lives_text.getGlobalBounds().size.y / 2.0f));

  return true;
}

// Update runs after event polling and before rendering
// use it for everything that needs to update between frames
void Game::update(float dt)
{
  dragSprite(dragged);
  if (accept_pressed || reject_pressed)
  {
	// setting the position of the result sprite in middle-top of passport
	sf::Vector2f result_pos;
	if (accept_pressed) 
	{
	  passport_result_texture.loadFromFile("../Data/Images/Critter Crossing/accept.png");
	  sf::Vector2f result_offset(
		(passport->getGlobalBounds().size.x / 2.0f) * 0.25f,
		(passport->getGlobalBounds().size.y / 2.0f) * 0.25f);
	  result_pos = passport->getPosition() + result_offset;
	}
	else if (reject_pressed)
	{
	  passport_result_texture.loadFromFile("../Data/Images/Critter Crossing/reject.png");
	  passport_result = new sf::Sprite(passport_result_texture);
	  sf::Vector2f result_offset(
		(passport->getGlobalBounds().size.x / 2.0f) * 0.1f,
		(passport->getGlobalBounds().size.y / 2.0f) * 0.25f);
	  result_pos = passport->getPosition() + result_offset;
	}
	passport_result->setPosition(result_pos);
  }
}

// Runs after update, use it to tell the window what to draw this frame
void Game::render()
{
  switch (game_state)
  {
  case GameState::MENU:
	window.draw(title_text);
	window.draw(play_text);
	window.draw(quit_text);
	break;
  case GameState::PLAYING:
	window.draw(background);
	window.draw(*character);
	window.draw(*passport);
	window.draw(*accept_button);
	window.draw(*reject_button);
	if (accept_pressed || reject_pressed)
	{
	  window.draw(*passport_result);
	}
	break;
  case GameState::CORRECT:
	window.draw(correct_text);
	window.draw(lives_text);
	window.draw(continue_text);
	break;
  case GameState::INCORRECT:
	window.draw(incorrect_text);
	window.draw(lives_text);
	window.draw(continue_text);
	break;
  case GameState::FINISHED:
	if (game_won)
	{
	  window.draw(game_won_text);
	}
	else
	{
	  window.draw(game_lost_text);
	}
	window.draw(restart_text);
	break;
  }
}

//Called by event polling when a MouseButtonPressed event is found
void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
  sf::Vector2f click = static_cast<sf::Vector2f>(event->position);
  if (event->button == sf::Mouse::Button::Left) 
  {
	if (passport->getGlobalBounds().contains(click))
	{
	  drag_offset = click - passport->getPosition();
	  dragged = passport;
	}
	else if (accept_button->getGlobalBounds().contains(click))
	{
	  accept_pressed = true;
	}
	else if (reject_button->getGlobalBounds().contains(click))
	{
	  reject_pressed = true;
	}
  }
  else if (event->button == sf::Mouse::Button::Right) 
  {
	if (accept_button->getGlobalBounds().contains(click) || reject_button->getGlobalBounds().contains(click))
	{
	  switched_buttons = !switched_buttons;
	  if (switched_buttons) 
	  {
		accept_button_texture.loadFromFile("../Data/Images/Critter Crossing/accept.png");
		accept_button->setTexture(accept_button_texture);
		reject_button_texture.loadFromFile("../Data/Images/Critter Crossing/reject.png");
		reject_button->setTexture(reject_button_texture);
	  }
	  else
	  {
		accept_button_texture.loadFromFile("../Data/Images/Critter Crossing/accept button.png");
		accept_button->setTexture(accept_button_texture);
		reject_button_texture.loadFromFile("../Data/Images/Critter Crossing/reject button.png");
		reject_button->setTexture(reject_button_texture);
	  }
	}
  }
}

//Called by event polling when a MouseButtonReleased event is found
void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
	if (event->button == sf::Mouse::Button::Left)
	{
	  dragged = nullptr;
	}

	if (passport->getGlobalBounds().findIntersection(character->getGlobalBounds()) && (accept_pressed || reject_pressed))
	{
	  if (lives > 0)
	  {
		game_won = checkPassportStamp();
		if (game_won)
		{
		  game_state = GameState::CORRECT;
		}
		else
		{
		  lives--;
		  if (lives == 0)
		  {
			game_state = GameState::FINISHED;
			game_won = checkPassportStamp();
		  }
		  else
		  {
			game_state = GameState::INCORRECT;
		  }
		  lives_text.setString("Lives: " + std::to_string(lives));
		}
	  }
	}
}

// Called by event polling when a KeyPressed event is found
void Game::keyPressed(const sf::Event::KeyPressed* event)
{
	// You can tell which button was pressed by the scancode to SFML's definitions of keyboard keys
	if (event->scancode == sf::Keyboard::Scancode::R && game_state == GameState::FINISHED)
	{
	  restartGame();
	}

	if (game_state == GameState::MENU) 
	{
	  if (event->scancode == sf::Keyboard::Scancode::A || event->scancode == sf::Keyboard::Scancode::D || 
		event->scancode == sf::Keyboard::Scancode::Left || event->scancode == sf::Keyboard::Scancode::Right)
	  {
		menu_selection = (menu_selection == Menu::PLAY) ? Menu::QUIT : Menu::PLAY;
		if (menu_selection == Menu::PLAY)
		{
		  menu_selection = Menu::PLAY;
		  play_text.setString("> Play <");
		  quit_text.setString("Quit");
		}
		else
		{
		  menu_selection = Menu::QUIT;
		  play_text.setString("Play");
		  quit_text.setString("> Quit <");
		}
	  }
	  else if (event->scancode == sf::Keyboard::Scancode::Enter)
	  {
		if (menu_selection == Menu::PLAY)
		{
		  game_state = GameState::PLAYING;
		}
		else
		{
		  window.close();
		}
	  }
	}
	else if (game_state == GameState::CORRECT || game_state == GameState::INCORRECT)
	{
	  if (event->scancode == sf::Keyboard::Scancode::Enter) 
	  {
		restartGame();
	  }
	}
}

// Called by event polling when a KeyReleased event is found
void Game::keyReleased(const sf::Event::KeyReleased* event)
{
	// Works the same way as KeyPressed
	if (event->scancode == sf::Keyboard::Scancode::W)
	{
		// W was released
	}

}

void Game::newAnimal()
{
  animal_index = rand() % 3;
  passport_index = rand() % 3;
  std::cout << "Animal index: " << animal_index << "\nPassport index: " << passport_index << std::endl;
  should_accept = (animal_index == passport_index);

  character = new sf::Sprite(characters[animal_index]);
  character->setScale({1.5, 1.5});
  character->setPosition(sf::Vector2f(window.getSize().x / 12, window.getSize().y / 12));

  passport = new sf::Sprite(passports[passport_index]);
  passport->setScale({ 0.6, 0.6 });
  passport->setPosition(sf::Vector2f(window.getSize().x / 2.25, window.getSize().y / 3));


  if (animal_index == 1)
  {
	character->setScale({ 1, 1 });
  }
}

void Game::dragSprite(sf::Sprite* sprite) 
{
  if (sprite != nullptr) 
  {
	sf::Vector2i mouse_pos = sf::Mouse::getPosition(window);
	sf::Vector2f mouse_posf = static_cast<sf::Vector2f>(mouse_pos);

	sf::Vector2f drag_pos = mouse_posf - drag_offset;
	sprite->setPosition({ drag_pos.x, drag_pos.y });
  }
}

bool Game::checkPassportStamp()
{ 
  if ((accept_pressed && should_accept) || (reject_pressed && !should_accept))
  {
	return true;
  }
  else
  {
	return false;
  }
}

void Game::restartGame() 
{
  game_won = false;
  accept_pressed = false;
  reject_pressed = false;
  should_accept = false;
  dragged = nullptr;
  switched_buttons = false;
  accept_button->setTexture(accept_button_texture);
  reject_button->setTexture(reject_button_texture);
  drag_offset = sf::Vector2f(0, 0);
  game_state = GameState::PLAYING;
  if (lives <= 0)
  {
    lives = 3;
	lives_text.setString("Lives: " + std::to_string(lives));
  }
  newAnimal();
}

// TODO:
// add timer and number of applicants to accept before game ends