#ifndef TETRIS_H
#define TETRIS_H

#include <array>
#include <string>

/// @brief Fixed-size matrix type implemented as a 2D std::array.
/// @tparam T Element type
/// @tparam Rows Number of rows (compile-time constant)
/// @tparam Cols Number of columns (compile-time constant)
/// 
/// @note Memory layout is row-major: matrix[row][column]
template<typename T, std::size_t Rows, std::size_t Cols>
using matrix = std::array<std::array<T, Cols>, Rows>;

/// @brief Game lifecycle state
enum class State {
    GameNotStarted, // Pre-game state (start scene)
    InGame,         // Active gameplay state (game scene)
    GameOver        // Post-game state (game over scene)
};

/// @brief Player input actions for game control
enum class Action {
    None,
    Quit,
    Start,
    Drop,
    Left,
    Right,
    Rotate
};

/// @brief Block types of tetris grid
enum class Block {
    Empty,  // No block
    Red,    // Z-block
    Green,  // S-block
    Yellow, // L-block
    Blue,   // J-block
    Purple, // T-block
    Cyan,   // I-block
    White   // O-block
};

/// @brief Types of tetramino shapes
enum class TetraminoType {
    L,
    J,
    S,
    Z,
    T,
    O,
    I
};

/// @brief Represents a tetromino with position, type, and color
struct tetramino {
    TetraminoType type;         // Shape type
    Block color;                // Color of the shape
    matrix<int, 4, 2> pos = {}; // 4 blocks coordinates (2nd position is rotation center)
};

class Tetris {
public:
    void run(); // Main loop
private:
    /* Flags */

    bool running = true;     // Main loop control flag
    bool is_falling = false; // Is tetromino currently falling?

    State state = State::GameNotStarted; // Game state
    Action action = Action::None;        // Player action

    int fall_counter = 1; // Frames counter until next drop
    
    /* Constants */

    static constexpr int WIDTH = 10;  // Playfield width in blocks
    static constexpr int HEIGHT = 20; // Playfield height in blocks
    
    const std::string empty_block = ". "; // Empty cell representation

    /* Variables */
       
    matrix<Block, HEIGHT, WIDTH> play_field = {}; // Main game grid (y, x)

    TetraminoType next_tetramino; // Next shape
    tetramino current_tetramino;  // Active falling shape

    int score; // Current player score
    int level; // Current game level (level / 10)
    int lines; // Total lines cleared

    /* IO methods */

    void input();        // Process user input
    void output() const; // Render game state
    void show_start_scene() const;     // Display start screen
    void show_game_scene() const;      // Display gameplay
    void show_game_over_scene() const; // Display game over screen
    void wait() const; // Frame timing control
                       
    /* Game methods */

    void do_action(); // Execute player action
    void check_and_remove_lines(); // Check for completed lines
    bool check_line(int y) const;                   // Check if line y is full
    void remove_lines(int first_line, int f_lines); // Remove lines and shift down
    void scoring_for_lines(int f_lines);            // Calculate score for cleared lines
    void add_tetramino();  // Spawn new tetromino
    void tetramino_fall(); // Handle tetromino falling logic
    bool try_set_pos(matrix<int, 4, 2> new_pos, bool new_tetramino); // Validate and set position
};

#endif
