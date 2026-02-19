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

class Jugador : public Entidad {
	int vidas;
	int puntos;
public:
	Jugador(int _x, int _y) : Entidad(_x, _y, CYAN), vidas(3), puntos(0) {}
	
	void dibujar() override {
		textcolor(color);
		putchxy(x, y, 'A');
		putchxy(x - 1, y, '<');
		putchxy(x + 1, y, '>');
	}
	
	void mover(char tecla) {
		borrar();
		putchxy(x-1, y, ' '); putchxy(x+1, y, ' '); 
		if (tecla == 'a' && x > 2) x--;
		if (tecla == 'd' && x < ANCHO - 2) x++;
		dibujar();
	}
	
	void recibirDanio() {
		vidas--;
		for(int i=0; i<3; i++) { 
			borrar(); Sleep(50);
			dibujar(); Sleep(50);
		}
	}
	
	int getVidas() { return vidas; }
	void sumarPuntos(int p) { puntos += p; }
	int getPuntos() { return puntos; }
};
