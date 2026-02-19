#include <iostream>
#include <conio2.h>
#include <windows.h>
#include <time.h>

using namespace std;

#define ANCHO 80
#define ALTO 25
#define MAX_BALAS 10
#define MAX_ENEMIGOS 20

class Entidad {
protected:
	int x, y;
	int color;
public:
	Entidad(int _x, int _y, int _c) : x(_x), y(_y), color(_c) {}
	virtual void dibujar() = 0;
	void borrar() {
		putchxy(x, y, ' ');
	}
	int getX() { return x; }
	int getY() { return y; }
};
