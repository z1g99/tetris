#include <iostream>
#include <windows.h>
#include <thread>
#include <conio.h>
#include <vector>
#include "tetris.h"
#include "utils.h"

using namespace std::chrono_literals;

void Tetris::run() {
    SetConsoleOutputCP(CP_UTF8); // enable unicode
    std::cout << "\e[?25l"; // disable cursor
    system("cls"); // clear terminal
    srand(time(NULL)); // set random generator seed

    // main loop
    while(running) {
        // frame
        input();
        do_action();
        if (state == State::InGame) {
            if (!is_falling) {
                check_and_remove_lines();
                add_tetramino();
            } else {
                tetramino_fall();
            }
        }
        output();
        wait();
    }

    system("cls");
    std::cout << "\e[?25h"; // enable cursor
}

void Tetris::input() {
    if (_kbhit()) {
        switch (_getch()) {
            case 'q':
                action = Action::Quit;
                break;
            case ' ':
                action = Action::Start;
                break;
            case 'w':
                action = Action::Rotate;
                break;
            case 's':
                action = Action::Drop;
                break;
            case 'd':
                action = Action::Right;
                break;
            case 'a':
                action = Action::Left;
                break;
        }
    } else {
        action = Action::None;
    }
}
void Tetris::output() const {
    switch (state) {
        case State::GameNotStarted:
            show_start_scene();
            break;
        case State::InGame:
            show_game_scene();
            break;
        case State::GameOver:
            show_game_over_scene();
            break;
    }
    std::cout << "\033[H\r";
}

void Tetris::show_start_scene() const {
    std::cout << 
    " ███████████ ██████████ ███████████ ███████████   █████  █████████ " << newl <<
    "░█░░░███░░░█░░███░░░░░█░█░░░███░░░█░░███░░░░░███ ░░███  ███░░░░░███" << newl <<
    "░   ░███  ░  ░███  █ ░ ░   ░███  ░  ░███    ░███  ░███ ░███    ░░░ " << newl <<
    "    ░███     ░██████       ░███     ░██████████   ░███ ░░█████████ " << newl <<
    "    ░███     ░███░░█       ░███     ░███░░░░░███  ░███  ░░░░░░░░███" << newl <<
    "    ░███     ░███ ░   █    ░███     ░███    ░███  ░███  ███    ░███" << newl <<
    "    █████    ██████████    █████    █████   █████ █████░░█████████ " << newl <<
    "   ░░░░░    ░░░░░░░░░░    ░░░░░    ░░░░░   ░░░░░ ░░░░░  ░░░░░░░░░  " << newl << newl <<
    "W: Rotate, S: Drop, A: Left, D: Right, Q: Quit" << newl <<
    "Press SPACE to start" << newl;
}

void Tetris::show_game_scene() const {
    Block block;

    std::cout << "┌" << repeat(WIDTH * 2, "─") << "┐"; 
    std::cout << " ┌──NEXT──┐" << newl;
    for (int h = 0; h < HEIGHT; h++) {
        std::cout << "│";
        for (int w = 0; w < WIDTH; w++) { 
            block = play_field[h][w];
            if (block == Block::Empty) {
                std::cout << empty_block;
            } else {
                std::cout << "\033[4" << static_cast<int>(block) << "m  \033[0m";
            }
        }
        std::cout << "│";
        switch (h) {
            case 0:
            case 3:
                std::cout << " │        │";
                break;
            case 1:
                switch (next_tetramino) {
                    case TetraminoType::L:
                        std::cout << " │    \033[43m  \033[0m  │";
                        break;
                    case TetraminoType::J:
                        std::cout << " │\033[44m  \033[0m      │";
                        break;
                    case TetraminoType::S:
                        std::cout << " │  \033[42m    \033[0m  │";
                        break;
                    case TetraminoType::Z:
                        std::cout << " │\033[41m    \033[0m    │";
                        break;
                    case TetraminoType::T:
                        std::cout << " │\033[45m      \033[0m  │";
                        break;
                    case TetraminoType::O:
                        std::cout << " │  \033[47m    \033[0m  │";
                        break;
                    case TetraminoType::I:
                        std::cout << " │        │";
                        break;
                }
                break;
            case 2:
                switch (next_tetramino) {
                    case TetraminoType::L:
                        std::cout << " │\033[43m      \033[0m  │";
                        break;
                    case TetraminoType::J:
                        std::cout << " │\033[44m      \033[0m  │";
                        break;
                    case TetraminoType::S:
                        std::cout << " │\033[42m    \033[0m    │";
                        break;
                    case TetraminoType::Z:
                        std::cout << " │  \033[41m    \033[0m  │";
                        break;
                    case TetraminoType::T:
                        std::cout << " │  \033[45m  \033[0m    │";
                        break;
                    case TetraminoType::O:
                        std::cout << " │  \033[47m    \033[0m  │";
                        break;
                    case TetraminoType::I:
                        std::cout << " │\033[46m        \033[0m│";
                        break;
                }
                break;
            case 4:
                std::cout << " └────────┘";
                break;
            case 6:
                std::cout << " Score: " << score;
                break;
            case 8:
                std::cout << " Level: " << level;
                break;
            case 10:
                std::cout << " Lines: " << lines;
                break;
        }
        std::cout << newl;
    }
    std::cout << "└" << repeat(WIDTH * 2, "─") << "┘";
}

void Tetris::show_game_over_scene() const {
    std::cout <<
    "   █████████    █████████   ██████   ██████ ██████████       ███████    █████   █████ ██████████ ███████████  " << newl <<
    "  ███░░░░░███  ███░░░░░███ ░░██████ ██████ ░░███░░░░░█     ███░░░░░███ ░░███   ░░███ ░░███░░░░░█░░███░░░░░███ " << newl <<
    " ███     ░░░  ░███    ░███  ░███░█████░███  ░███  █ ░     ███     ░░███ ░███    ░███  ░███  █ ░  ░███    ░███ " << newl <<
    "░███          ░███████████  ░███░░███ ░███  ░██████      ░███      ░███ ░███    ░███  ░██████    ░██████████  " << newl <<
    "░███    █████ ░███░░░░░███  ░███ ░░░  ░███  ░███░░█      ░███      ░███ ░░███   ███   ░███░░█    ░███░░░░░███ " << newl <<
    "░░███  ░░███  ░███    ░███  ░███      ░███  ░███ ░   █   ░░███     ███   ░░░█████░    ░███ ░   █ ░███    ░███ " << newl <<
    " ░░█████████  █████   █████ █████     █████ ██████████    ░░░███████░      ░░███      ██████████ █████   █████" << newl <<
    "  ░░░░░░░░░  ░░░░░   ░░░░░ ░░░░░     ░░░░░ ░░░░░░░░░░       ░░░░░░░         ░░░      ░░░░░░░░░░ ░░░░░   ░░░░░ " << newl <<
    "Score: " << score << ", Lines: " << lines << ", Level: " << level << newl <<
    "Press SPACE to restart" << newl;
}

void Tetris::wait() const {
    std::this_thread::sleep_for(17ms); // ~60 fps
}

void Tetris::do_action() {
    if (action == Action::Quit) {
        running = false;
    }

    if (state == State::InGame) {
        // in-game actions
        matrix<int, 4, 2> new_pos = current_tetramino.pos;

        switch (action) {
            case Action::Drop:
                for (int i = 0; i < 4; i++) {
                    new_pos[i][1]++;
                }
                score++; // scoring
                break;
            case Action::Left:
                for (int i = 0; i < 4; i++) {
                    new_pos[i][0]--;
                }
                break;
            case Action::Right:
                for (int i = 0; i < 4; i++) {
                    new_pos[i][0]++;
                }
                break;
            case Action::Rotate:
                if (current_tetramino.type != TetraminoType::O) {
                    std::array<int, 2> center = current_tetramino.pos[1];

                    for (int i = 0; i < 4; i++) {
                        new_pos[i][0] = center[0] - current_tetramino.pos[i][1] + center[1];
                        new_pos[i][1] = center[1] + current_tetramino.pos[i][0] - center[0];
                    }
                }
                break;
        }

        try_set_pos(new_pos, false);
    } else {
        if (action == Action::Start) {
            state = State::InGame;
            // reset
            play_field = {};
            score = level = lines = 0;
            next_tetramino = static_cast<TetraminoType>(rand() % 7);
            system("cls");
        }
    }
}

void Tetris::check_and_remove_lines() {
    for (int y = 0; y < HEIGHT; y++) {
        if (check_line(y)) {
            int f_lines = 1;

            for (; f_lines <= 4 && check_line(y + f_lines); f_lines++) {}
            remove_lines(y, f_lines);

            lines += f_lines;
            level = lines / 10;

            scoring_for_lines(f_lines);

            break;
        }
    }
}

bool Tetris::check_line(int y) const {
    if (y >= HEIGHT) {
        return false;
    }

    for (int x = 0; x < WIDTH; x++) {
        if (play_field[y][x] == Block::Empty) {
            return false;
        }
    }
    return true;
}

void Tetris::remove_lines(int first_line, int f_lines) {
    for (int y = first_line - 1; y >= 0; y--) {
        play_field[y + f_lines] = play_field[y];

        if (y < f_lines) {
            play_field[y] = {};
        }
    }
}

void Tetris::scoring_for_lines(int f_lines) {
    switch (f_lines) {
        case 1:
            score += 40 * (level + 1);
            break;
        case 2:
            score += 100 * (level + 1);
            break;
        case 3:
            score += 300 * (level + 1);
            break;
        case 4:
            score += 1200 * (level + 1);
            break;
    }
}

void Tetris::add_tetramino() {
    int center_pos = WIDTH / 2 - 2;
    current_tetramino.type = next_tetramino;
    matrix<int, 4, 2> new_pos = {};

    switch (next_tetramino) {
        case TetraminoType::L:
            current_tetramino.color = Block::Yellow;
            new_pos = {{
                {{ center_pos, 1 }},
                {{ center_pos + 1, 1 }},
                {{ center_pos + 2, 0 }},
                {{ center_pos + 2, 1 }}
            }}; 
            break;
        case TetraminoType::J:
            current_tetramino.color = Block::Blue;
            new_pos = {{
                {{ center_pos + 2, 1 }},
                {{ center_pos + 1, 1 }},
                {{ center_pos, 1 }},
                {{ center_pos, 0}}
            }}; 
            break;
        case TetraminoType::S:
            current_tetramino.color = Block::Green;
            new_pos = {{
                {{ center_pos, 1 }},
                {{ center_pos + 1, 1 }},
                {{ center_pos + 1, 0 }},
                {{ center_pos + 2, 0 }}
            }}; 
            break;
        case TetraminoType::Z:
            current_tetramino.color = Block::Red;
            new_pos = {{
                {{ center_pos, 0 }},
                {{ center_pos + 1, 1 }},
                {{ center_pos + 1, 0 }},
                {{ center_pos + 2, 1 }}
            }}; 
            break;
        case TetraminoType::T:
            current_tetramino.color = Block::Purple;
            new_pos = {{
                {{ center_pos, 0 }},
                {{ center_pos + 1, 0 }},
                {{ center_pos + 1, 1 }},
                {{ center_pos + 2, 0 }}
            }}; 
            break;
        case TetraminoType::O:
            current_tetramino.color = Block::White;
            new_pos = {{
                {{ center_pos, 0 }},
                {{ center_pos, 1 }},
                {{ center_pos + 1, 0 }},
                {{ center_pos + 1, 1 }}
            }}; 
            break;
        case TetraminoType::I:
            current_tetramino.color = Block::Cyan;
            new_pos = {{
                {{ center_pos, 0 }},
                {{ center_pos + 1, 0 }},
                {{ center_pos + 2, 0 }},
                {{ center_pos + 3, 0 }}
            }}; 
            break;
    }

    bool result = try_set_pos(new_pos, true);

    if (result) {
        next_tetramino = static_cast<TetraminoType>(rand() % 7);
        is_falling = true;
    } else {
        system("cls");
        state = State::GameOver;
    }
}


void Tetris::tetramino_fall() {
    // the shape falls faster with each new level (up to 9th)
    int max_frames = std::max((48 - level * 5) / 4, 1);
    if (fall_counter >= max_frames) {
        fall_counter = 1;

        matrix<int, 4, 2> new_pos = current_tetramino.pos;
        for (int i = 0; i < 4; i++) {
            new_pos[i][1]++;
        }

        // if landed 
        if (!try_set_pos(new_pos, false)) {
           is_falling = false;
        } 
    } else {
        fall_counter++;
    }

}

bool Tetris::try_set_pos(matrix<int, 4, 2> new_pos, bool new_tetramino) {
    matrix<int, 4, 2> old_pos = current_tetramino.pos;
    std::vector<std::array<int, 2>> intersection_coords = {};
 
    // detection of new positions (their coords) that intersect with old ones
    for (int npi = 0; npi < 4; npi++) {
        for (int opi = 0; opi < 4; opi++) {
            if (new_pos[npi] == old_pos[opi]) {
                intersection_coords.push_back(new_pos[npi]);
            }
        }
    }

    // checking new positions
    for (int npi = 0; npi < 4; npi++) {
        // out of bound
        if (new_pos[npi][0] < 0 || new_pos[npi][1] < 0 
        || new_pos[npi][0] >= WIDTH || new_pos[npi][1] >= HEIGHT) {
            return false;
        }

        // collision
        bool finded = false;

        for (int cbi = 0; cbi < std::size(intersection_coords); cbi++) {
            if (intersection_coords[cbi] == new_pos[npi]) {
                finded = true;
            }
        }

        if (!finded && play_field[new_pos[npi][1]][new_pos[npi][0]] != Block::Empty) {
            return false;
        }
    }

    // draw new and erase old (do not erase if there is an intersection)
    for (int i = 0; i < 4; i++) {
        current_tetramino.pos[i] = new_pos[i];
        play_field[new_pos[i][1]][new_pos[i][0]] = current_tetramino.color;

        bool finded = false;

        for (int cbi = 0; cbi < std::size(intersection_coords); cbi++) {
            if (intersection_coords[cbi] == old_pos[i]) {
                finded = true;
            }
        }

        if (!finded && !new_tetramino) {
            play_field[old_pos[i][1]][old_pos[i][0]] = Block::Empty;
        }
    }

    return true;
}
