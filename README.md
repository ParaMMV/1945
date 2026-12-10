# 1945
2D top down shooting game!

test your flight skills against the enemy forces and try to get the highest score you can!

https://github.com/user-attachments/assets/f167c25f-9cba-4e1f-8cb1-eb6a106fbd9e

## USER GUIDE:
Controls:

W - move upwards  
S - move downwards  
A - move left  
D - move right  
Spacebar - Shoot  

## Developer Guidelines
### Requirements

- C compiler supporting C99 or later.  
- Raylib.      
- Clove Unit Testing framework (if running the unit tests).  

### Building and Running  

- Clone or download the repository.  
- Make sure the required dependencies are installed.  
- Build the project using the provided build configuration.  
- Run the generated executable.  

### Project Structure

The project is organized into separate modules to keep the code maintainable and easy to extend:    
- entities/ – Game entities, such as the player, enemies and bullets.  
- helpers/ – Utility modules, collections, audio management and other shared functionality.  
- UI/ – HUD and user interface elements.  
- game/ – Game configuration and game logic.  

### Development Notes

- Keep code modular and organized.  
- Use descriptive names for functions and variables.  
- Separate game logic, rendering and resource management whenever possible.  
- Release allocated resources before shutting down the game.  
- Add unit tests when introducing or modifying important functionality.  

### Missing features

- Diagonal movement: while still present by modifying the enemy direction manually, it's missing the required randomized spawn and sprite association, Cut out due to time costraints.  
- Perks: Not implemented due to time constraints.

### Credits

- Game Development (and Bugs) - Davide Paratici  
- Sprite atlas - Federico de Felici (professor), Lorenzo De Martino (Polished Atlas)  
- Unit Testing Framework (Clove Unit) - Federico de Felici (https://github.com/fdefelici/clove-unit)  
- Music & Sound Effects - Pixabay (https://pixabay.com/sound-effects/)  
