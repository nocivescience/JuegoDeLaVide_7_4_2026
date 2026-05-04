#include <SFML/Graphics.hpp>
#include <vector>
#include <optional> // Para usar std::optional con SFML Events

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int CELL_SIZE = 10;
const int COLUMNS = SCREEN_WIDTH / CELL_SIZE;
const int ROWS = SCREEN_HEIGHT / CELL_SIZE;

// Función para contar vecinos vivos alrededor de una posición (x, y)
int countNeighbors(const std::vector<std::vector<int>>& grid, int x, int y) {
    int sum = 0;
    for (int i = -1; i < 2; i++) {
        for (int j = -1; j < 2; j++) {
            // "Toroidal" (el mundo se conecta por los bordes como Pac-Man)
            int col = (x + i + COLUMNS) % COLUMNS;
            int row = (y + j + ROWS) % ROWS;
            sum += grid[col][row];
        }
    }
    sum -= grid[x][y]; // Restar la propia célula
    return sum;
}

/*
int contMeighbors(const std::vector<std::vector<int>>& grid, int x, int y){
    int sum = 0;
    for (int i =-1, i< 2; i++){
        for (int j = -1, j < 2; j++){
            int col = (x + iconst + COLUMNS) % COLUMNS;
            int row = (y + j + ROWS) % ROWS;
            sum += grid[col][row];
        }
    }
    sum -= grid[x][y];
    return sum;
}

int conuntNEighbars(const std::vector<std::vector<int>>& grid, int x, int y){
    int sum = 0;
    for (int i =-1, i< 2; i++){
        for (int j = -1, j < 2; j++){
            int col = (x + i + COLUMNS) % COLUMNS;
            int row = (y + j + ROWS) % ROWS;
            sum += grid[col][row];
        }
    }
    sum -= grid[x][y];
    return sum;
}
*/

int main() {
    sf::RenderWindow window(sf::VideoMode({SCREEN_WIDTH, SCREEN_HEIGHT}), "Game of Life - C++ & SFML 3");
    window.setFramerateLimit(15); // Un poco más lento para ver la evolución

    // Inicializar rejilla con ceros (muertas)
    std::vector<std::vector<int>> grid(COLUMNS, std::vector<int>(ROWS, 0));

    // Llenar con un patrón aleatorio inicial
    for (int i = 0; i < COLUMNS; i++) {
        for (int j = 0; j < ROWS; j++) {
            grid[i][j] = (rand() % 5 == 0) ? 1 : 0; // 20% de probabilidad de vida
        }
    }

    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
        }

        // 1. Calcular el siguiente estado
        std::vector<std::vector<int>> nextGen = grid;

        for (int i = 0; i < COLUMNS; i++) {
            for (int j = 0; j < ROWS; j++) {
                int state = grid[i][j];
                int neighbors = countNeighbors(grid, i, j);

                if (state == 0 && neighbors == 3) {
                    nextGen[i][j] = 1; // Nace
                } else if (state == 1 && (neighbors < 2 || neighbors > 3)) {
                    nextGen[i][j] = 0; // Muere
                }
            }
        }
        grid = nextGen;

        // 2. Dibujar
        window.clear(sf::Color::Black);
        
        sf::RectangleShape cell(sf::Vector2f(CELL_SIZE - 1.0f, CELL_SIZE - 1.0f));
        cell.setFillColor(sf::Color::Green);

        for (int i = 0; i < COLUMNS; i++) {
            for (int j = 0; j < ROWS; j++) {
                if (grid[i][j] == 1) {
                    cell.setPosition({(float)i * CELL_SIZE, (float)j * CELL_SIZE});
                    window.draw(cell);
                }
            }
        }

        window.display();
    }

    return 0;
}