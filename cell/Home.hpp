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
    AttrType GetAttr() const override;
    ColorPair GetColorPair() const override;
    virtual HomeCheckResult Check() const;
    
    int GetTargetNumber() const { return targetNumber; }

    CellType GetType() const override;


};

//////////   TODO END   ////////////////////////////////////