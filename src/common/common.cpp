// #include "common.h"
// #include <fstream>
// using namespace std;

// bool loadFile(string filename, string table[][MAX_COLS], int &rowCount, int cols) {
//     rowCount = 0;
//     ifstream file(filename);
//     if (!file.is_open()) return false;

//     while (rowCount < MAX_ROWS && getline(file, table[rowCount][0], '|')) {
//         for (int j = 1; j < cols - 1; j++) {
//             getline(file, table[rowCount][j], '|');
//         }
//         getline(file, table[rowCount][cols - 1]); // last column until Enter
//         rowCount++;
//     }

//     file.close();
//     return true;
// }

// bool saveFile(string filename, string table[][MAX_COLS], int rowCount, int cols) {
//     ofstream file(filename);
//     if (!file.is_open()) return false;

//     for (int i = 0; i < rowCount; i++) {
//         for (int j = 0; j < cols; j++) {
//             file << table[i][j];
//             if (j < cols - 1) file << "|";
//         }
//         file << "\n";
//     }

//     file.close();
//     return true;
// }