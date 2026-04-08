#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;


class Boat {
public:
    int space;
    char positions[10][10];
    string direction;

    Boat(int space, string direction, int firstPositionX, int firstPositionY);
};


Boat::Boat(int space, string direction, int firstPositionX,
           int firstPositionY): space(space), direction(direction) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            positions[i][j] = ' ';
        }
    }
    if (direction == "h") {
        for (int i = 0; i < space; i++) {
            positions[firstPositionY][i + firstPositionX] = '0';
        }
    } else if (direction == "v") {
        for (int i = 0; i < space; i++) {
            positions[i + firstPositionY][firstPositionX] = '0';
        }
    } else if (direction == "d") {
        for (int i = 0; i < space; i++) {
            positions[i + firstPositionY][i + firstPositionX] = '0';
        }
    }
}


void showGrid(char grid[10][10]) {
    for (int i = 0; i <= 10; i++) {
        cout << i << "  ";
    }
    cout << endl;
    for (int i = 0; i <= 9; i++) {
        int iterator = i + 97;
        cout << (char) iterator;
        cout << " ";
        for (int j = 0; j < 10; j++) {
            if (grid[i][j] == ' ') {
                cout << "[ ]";
                continue;
            }
            cout << " " << grid[i][j] << " ";
        }
        cout << endl;
    }
}

void updateGrid(char grid[10][10], const Boat &boat) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (boat.positions[i][j] == '0') {
                grid[i][j] = '0';
            }
        }
    }
}

bool checkIfSpaceFree(char grid[10][10], Boat &boat) {
    // char testGrid[10][10];
    // for (int i = 0; i < 10; i++) {
    //     for (int j = 0; j < 10; j++) {
    //         testGrid[i][j] = ' ';
    //     }
    // }
    // updateGrid(testGrid, boat);
    // for (int i = 0; i < 10; i++) {
    //     for (int j = 0; j < 10; j++) {
    //         if (grid[i][j] == '0' && testGrid[i][j] == '0' && (grid[i - 1][j - 1] == '0' && grid[i][j - 1] == '0'
    //             && grid[i + 1][j - 1] == '0' && grid[i - 1][j] == '0' && grid[i + 1][j] == '0'
    //             && grid[i - 1][j + 1] == '0' && grid[i][j + 1] == '0' && grid[i + 1][j + 1] == '0')) {
    //             cout<<"Placement error";
    //             return false;
    //         }
    //     }
    // }
    // return true;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (boat.positions[i][j] == '0') {
                for (int di = -1; di <= 1; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        int ni = i + di;
                        int nj = j + dj;
                        if (ni >= 0 && ni < 10 && nj >= 0 && nj < 10) {
                            if (grid[ni][nj] == '0') {
                                return false;
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}


void placeBoats(char grid[10][10]) {
    vector<int> boats = {0, 4};
    for (int i = 0; i < boats.size(); i++) {
        int placed = 0;
        while (placed < boats[i]) {
            showGrid(grid);
            cout << "Enter boat " << i << endl;
            int boatPositionX;
            int boatPositionY;
            string boatDirection;
            cout << "Enter boat position x: ";
            cin >> boatPositionX;
            cout << "Enter boat position y: ";
            cin >> boatPositionY;
            cout << "Enter boat direction (horizontal, vertical, diagonal): ";
            cin >> boatDirection;
            if (boatPositionX > 0 && boatPositionX < 10 && boatPositionY > 0 && boatPositionY < 10 && (
                    boatDirection == "h" || boatDirection == "v" || boatDirection == "d")) {
                Boat boat(i, boatDirection, boatPositionX, boatPositionY);
                if (checkIfSpaceFree(grid, boat)) {
                    updateGrid(grid, boat);
                    placed++;
                } else {
                    cout << "Space is taken" << endl;
                }
            } else {
                cout << "Invalid position or direction" << endl;
            }
        }
    }
}

void botPlaceBoats(char grid[10][10]) {
    vector<int> boats = {0, 4};
    for (int i = 0; i < boats.size(); i++) {
        int placed = 0;
        while (placed < boats[i]) {
            int boatPositionX = rand() % 10;
            int boatPositionY = rand() % 10;
            int boatDirectionNumber = rand() % 3;
            string boatDirection;
            if (boatDirectionNumber == 0) {
                boatDirection = "h";
            } else if (boatDirectionNumber == 1) {
                boatDirection = "v";
            } else {
                boatDirection = "d";
            }
            Boat boat(i, boatDirection, boatPositionX, boatPositionY);
            if (checkIfSpaceFree(grid, boat)) {
                updateGrid(grid, boat);
                placed++;
            }
        }
    }
    showGrid(grid);
}


int main() {
    srand(time(0));
    char grid[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            grid[i][j] = ' ';
        }
    }

    placeBoats(grid);
    showGrid(grid);
    // botPlaceBoats(grid);


    return 0;
}
