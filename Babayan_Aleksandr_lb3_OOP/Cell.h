#pragma once
#include "Robot.h"

enum class CellStatusType { Slow, Overload, Burn, Shield };

class Cell {
   private:
	bool type;     // True - Проходима, False - не проходима
	Robot* robot;  // Типы роботов - 0 - Пустота, 1 - Наш робот, 3 - Враг, 2 - Союзник
	char s;
	int resistance;  // 1 - обычная проходимость(игрок может пройти со скоростью 1), 2 - чуть выше
	                 // степень(скорость 2>), 3 - очень редкая степень(cкорость >3);
	bool isExplored = false;    // Открыта ли клетка игроком ранее
	bool isVisibleNow = false;  // Видна ли сейчас
	std::vector<CellStatusType> cellStatuses;

   public:
	Cell(bool value = true, int res = 1);
	bool isPassable() const;
	bool hasRobot() const;
	Robot* getRobot();
	void setRobot(Robot* robot);
	void setFactory();
	bool isFactory() const;
	int getResistance() const;
	void setResistance(int value);
	bool getIsExplored() const;
	void setExplored(bool explored);
	bool getIsVisibleNow() const;
	void setVisibleNow(bool visible);
	void addCellStatus(CellStatusType type);
	void removeStatusAt(int index);
	int getStatusCount() const;
	const std::vector<CellStatusType>& getCellStatuses() const;
	bool hasStatuses() const;
};