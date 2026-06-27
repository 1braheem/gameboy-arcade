#ifndef Grid_H
#define Grid_H

const int resolutionX = 960;
const int resolutionY = 960;
const int windowSizeX = 800;
const int windowSizeY = 800;
const int boxPixelsX = 32;
const int boxPixelsY = 32;
const int playableLeftColumns = 3;
const int playableRightColumns = 27;
const int playableTopRows = 5;
const int playableBottomRows = 26;
const int gameRows = resolutionX / boxPixelsX;
const int gameColumns = resolutionY / boxPixelsY;

class Grid {
public:
    int rows, columns, boxWidth, boxHeight;
    Grid(int rows, int cols, int boxWidth, int boxHeight)
        : rows(rows), columns(cols), boxWidth(boxWidth), boxHeight(boxHeight) {}
};

#endif
