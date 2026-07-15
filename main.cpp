#include <stdio.h>
#include <windows.h>
#include <conio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <mmsystem.h>
#include <SFML/Audio.hpp> // Incluimos solo el módulo de Audio
#include <iostream>
#include <vector>

#define TBL_CLR 15
#define SQR_CLR 9
#define SPCX 3
#define SPCY 4

#define ESC 27 //ESCAPE
#define RIGHT 77 //M
#define LEFT 75 //K
#define DOWN 80 //P
#define UP 72 //H
#define ENTER 13 //ENTER
#define FILAS 2 //FILAS
#define COLUMNAS 5 //COLUMNAS

#include "music.h"
#include "funciones.h"
#include "score.h"
#include "listaS.h"
#include "menu.h"
#include "portada.h"

int main()
{
	system("MODE 200, 700");
	sf::Music musica;
	if (!musica.openFromFile("music\\game.ogg"))
	{
	    std::cout << "Error: No se pudo cargar el archivo." << std::endl;
	    return -1;
	}
	musica.setVolume(20);
	musica.setLoop(true);
	musica.play();
	cargarScoresDesdeArchivo();
	ChargeMusic();
	mainPortada();
	musica.stop();
	paco();
	getch();
	
	return 0;
}

