
#include <bits/stdc++.h>
using namespace std;

int N, R, C;
vector<vector<int>> grid;

bool issafe(int num, int r, int c) {

    for (int i = 0; i < N; i++) {
        if (grid[r][i] == num || grid[i][c] == num)
            return false;
    }

    // Find subgrid starting position
    int sr = (r / R) * R;
    int sc = (c / C) * C;

    // Check subgrid
    for (int i = sr; i < sr + R; i++) {
        for (int j = sc; j < sc + C; j++) {
            if (grid[i][j] == num)
                return false;
        }
    }

    return true;
}

bool generate(int pos = 0) {

    if (pos == N * N)
        return true;

    int r = pos / N;
    int c = pos % N;

    vector<int> nums(N);
    iota(nums.begin(), nums.end(), 1);

    shuffle(nums.begin(), nums.end(),
            mt19937(random_device{}()));

    for (int num : nums) {

        if (issafe(num, r, c)) {

            grid[r][c] = num;

            if (generate(pos + 1))
                return true;

            grid[r][c] = 0;
        }
    }

    return false;
}

int main() {

    // N = total grid size
    // R = subgrid rows
    // C = subgrid columns

    cin >> N >> R >> C;

    if (N <= 0 || R <= 0 || C <= 0 ||
        R * C != N || N % R != 0 || N % C != 0) {
        cout << "Invalid Sudoku dimensions";
        return 0;
    }

    grid.assign(N, vector<int>(N, 0));

    if (generate()) {

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                cout << grid[i][j] << " ";
            }
            cout << "\n";
        }

    } else {
        cout << "Generation failed";
    }

    return 0;
}
