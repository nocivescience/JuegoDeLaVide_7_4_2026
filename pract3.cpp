#include <SFML/Graphics.hpp>
#include <vector>
#include <optional> // Para usar std::optional con SFML Events

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int CELL_SIZE = 10;
const int COLUMNS = SCREEN_WIDTH / CELL_SIZE;
const int ROWS = SCREEN_HEIGHT / CELL_SIZE;

int countNeighborn(const std::vector<std::vector<int>> &grid, int x, int y)
{
    int sum = 0;
    for (int i = -1; i < 2; i++)
    {
        for (int j = -1; j < 2; j++)
        {
            int col = (x + i + COLUMNS) % COLUMNS;
            int row = (y + j + ROWS) % ROWS;
            sum += grid[col][row];
        }
    }
    sum -= grid[x][y];
    return sum;
}
int main() {
    // 1. Crear e inicializar la cuadrícula con ceros (todas muertas)
    std::vector<std::vector<int>> grid(COLUMNS, std::vector<int>(ROWS, 0));

    // 2. "Dibujar" un patrón simple (un bloque de 2x2)
    // Esto activará celdas para que tengan vecinos
    grid[10][10] = 1;
    grid[11][10] = 1;
    grid[10][11] = 1;
    grid[11][11] = 1;

    // 3. Invocar la función para una celda específica
    // Probemos con la celda (10, 10). Debería tener 3 vecinos vivos.
    int vecinos = countNeighborn(grid, 10, 10);

    // 4. Mostrar el resultado en consola
    sf::RenderWindow window(sf::VideoMode({SCREEN_WIDTH, SCREEN_HEIGHT}), "Conway's Game of Life");

    printf("La celda en (10,10) tiene %d vecinos vivos.\n", vecinos);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear();
        // Aquí iría la lógica de dibujo de SFML
        window.display();
    }

    return 0;
}