#include <SFML/Graphics.hpp>
#include <vector> // Para usar std::vector en lugar de arrays estáticos
#include <optional> // Para usar std::optional en el manejo de eventos
#include <optional> // Para usar std::optional en el manejo de eventos

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int CELL_SIZE = 10;
const int COLUMNS = SCREEN_WIDTH / CELL_SIZE;
const int ROWS = SCREEN_HEIGHT / CELL_SIZE;

int countNeighbors(const std::vector<std::vector<int>>& grid, int x, int y) {
    int sum =0;
    for (int i = -1; i < 2; i++) {
        for (int j = -1; j < 2; j++) {
            int col = (x + i + COLUMNS) % COLUMNS; // "Toroidal" (el mundo se conecta por los bordes como Pac
            int row = (y + j + ROWS) % ROWS; // "Toroidal" (el mundo se conecta por los bordes como Pac
            sum += grid[col][row];
        }
    }
}