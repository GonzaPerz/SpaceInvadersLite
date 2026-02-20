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

class Bala : public Entidad {
	bool activa;
	int dir; 
public:
	Bala() : Entidad(0, 0, WHITE), activa(false), dir(0) {}
	void disparar(int _x, int _y, int _c, int _d) {
		x = _x; y = _y; color = _c; dir = _d; activa = true;
	}
	bool estaActiva() { return activa; }
	void desactivar() { borrar(); activa = false; }
	
	void dibujar() override {
		if (!activa) return;
		textcolor(color);
		putchxy(x, y, (dir == -1) ? '|' : '*');
	}
	
	void mover() {
		if (!activa) return;
		borrar();
		y += dir;
		if (y < 2 || y > ALTO - 1) activa = false;
		else dibujar();
	}
};

class Enemigo : public Entidad {
protected:
	int resistencia;
public:
	Enemigo(int _x, int _y, int _c, int _r) : Entidad(_x, _y, _c), resistencia(_r) {}
	virtual void mover(int dx, int dy) {
		borrar();
		x += dx;
		y += dy;
		dibujar();
	}
	bool impacto() {
		resistencia--;
		if (resistencia <= 0) {
			borrar();
			return true;
		}
		return false;
	}
};

class EnemigoDebil : public Enemigo {
public:
	EnemigoDebil(int _x, int _y) : Enemigo(_x, _y, GREEN, 1) {}
	void dibujar() override {
		textcolor(color);
		putchxy(x, y, 'W');
	}
};

class EnemigoFuerte : public Enemigo {
public:
	EnemigoFuerte(int _x, int _y) : Enemigo(_x, _y, RED, 2) {}
	void dibujar() override {
		textcolor(color);
		putchxy(x, y, 'M');
	}
};

class Juego {
	Jugador* player;
	Enemigo* enemigos[MAX_ENEMIGOS];
	Bala balasPlayer[MAX_BALAS];
	Bala balasEnemigas[MAX_BALAS];
	int cantEnemigos;
	int dirEnemigos;
	
public:
	Juego() {
		player = new Jugador(ANCHO / 2, ALTO - 2);
		cantEnemigos = MAX_ENEMIGOS;
		dirEnemigos = 1;
		for (int i = 0; i < MAX_ENEMIGOS; i++) {
			int px = 5 + (i % 10) * 6;
			int py = 3 + (i / 10) * 2;
			if (i < 10) enemigos[i] = new EnemigoFuerte(px, py);
			else enemigos[i] = new EnemigoDebil(px, py);
		}
	}
	
	void dispararPlayer() {
		for (int i = 0; i < MAX_BALAS; i++) {
			if (!balasPlayer[i].estaActiva()) {
				balasPlayer[i].disparar(player->getX(), player->getY() - 1, YELLOW, -1);
				break;
			}
		}
	}
	
	void logicaEnemigos() {
		static int moveTimer = 0;
		if (++moveTimer < 10) return;
		moveTimer = 0;
		bool bajar = false;
		for (int i = 0; i < MAX_ENEMIGOS; i++) {
			if (enemigos[i] && ((enemigos[i]->getX() >= ANCHO - 2 && dirEnemigos == 1) || (enemigos[i]->getX() <= 2 && dirEnemigos == -1))) {
				bajar = true; break;
			}
		}
		int dx = bajar ? 0 : dirEnemigos;
		int dy = bajar ? 1 : 0;
		if (bajar) dirEnemigos *= -1;
		for (int i = 0; i < MAX_ENEMIGOS; i++) {
			if (enemigos[i]) {
				enemigos[i]->mover(dx, dy);
				if (rand() % 100 < 3) {
					for (int j = 0; j < MAX_BALAS; j++) 
						if (!balasEnemigas[j].estaActiva()) { balasEnemigas[j].disparar(enemigos[i]->getX(), enemigos[i]->getY() + 1, RED, 1); break; }
				}
			}
		}
	}
	
	void colisiones() {
		for (int i = 0; i < MAX_BALAS; i++) {
			if (balasPlayer[i].estaActiva()) {
				for (int j = 0; j < MAX_ENEMIGOS; j++) {
					if (enemigos[j] && balasPlayer[i].getX() == enemigos[j]->getX() && balasPlayer[i].getY() == enemigos[j]->getY()) {
						balasPlayer[i].desactivar();
						if (enemigos[j]->impacto()) { delete enemigos[j]; enemigos[j] = NULL; player->sumarPuntos(100); cantEnemigos--; }
					}
				}
			}
		}
	}
	
	void pantallaBienvenida() {
		clrscr();
		textcolor(YELLOW); gotoxy(ANCHO/2 - 10, 10); cout << "SPACE INVADERS LITE";
		textcolor(WHITE); gotoxy(ANCHO/2 - 12, 12); cout << "Controles: A - D | Espacio";
		gotoxy(ANCHO/2 - 12, 13); cout << "Alumno: Gonzalo Perez";
		gotoxy(ANCHO/2 - 10, 15); cout << "Presione una tecla...";
		getch(); clrscr();
	}
	
	void finalizar(bool gano) {
		clrscr();
		textcolor(gano ? GREEN : RED);
		gotoxy(ANCHO/2 - 5, ALTO/2); cout << (gano ? "VICTORIA" : "GAME OVER");
		Sleep(2000); exit(0);
	}
	
	void run() {
		pantallaBienvenida();
		player->dibujar();
		while (true) {
			textcolor(WHITE);
			gotoxy(2, 1); cout << "Puntos: " << player->getPuntos() << "   ";
			gotoxy(20, 1); cout << "Vidas: " << player->getVidas() << "   ";
			if (kbhit()) {
				char t = getch();
				if (t == 'a' || t == 'd') player->mover(t);
				if (t == ' ') dispararPlayer();
			}
			for (int i = 0; i < MAX_BALAS; i++) { balasPlayer[i].mover(); balasEnemigas[i].mover(); }
			logicaEnemigos(); colisiones();
			if (cantEnemigos <= 0) finalizar(true);
			Sleep(30);
		}
	}
};

int main() {
	srand(time(NULL));
	_setcursortype(_NOCURSOR);
	Juego partida;
	partida.run();
	return 0;
}
