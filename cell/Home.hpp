//////////     TODO     ////////////////////////////////////
/** Declare your Home class
 */
#pragma once

#include "Cell.hpp"

class Home : public Cell {
private:
    int targetNumber;

public:
    Home(Map* parent, int row, int col, int targetNumber);

    bool IsCorrect() const;
    char GetIcon() const override;
};

//////////   TODO END   ////////////////////////////////////