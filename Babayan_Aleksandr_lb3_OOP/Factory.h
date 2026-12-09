#pragma once

#include <random>
#include <vector>

class Field;
class Robot;

class Factory {
   private:
	int x1 = 0, y1 = 0;
	int x2 = 0, y2 = 0;
	int x3 = 0, y3 = 0;
	int x4 = 0, y4 = 0;
	std::random_device rd;
	std::mt19937 gen;

   public:
	Factory();
	Factory(const Factory& other);
	Factory& operator=(const Factory& other);
	void createFactory(int x, int y, Field& field);
	void factoryCycle(Field& field, std::vector<Robot*>& robots);
};