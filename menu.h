void paco();
void presenta_menu(int posX, int posY);
int scroll_menu(int PosX, int PosY, int cantOPc);

void paco(){
    int op = 0;
    int x = 29, y = 8;
    int ren = 2, col = 4, ancho = 5, alto = 5;
    
    sf::Music musica2;
	if (!musica2.openFromFile("music\\tension.ogg"))
	{
	    std::cout << "Error: No se pudo cargar el archivo." << std::endl;
	    return;
	}
	musica2.setVolume(20);
	musica2.setLoop(true);
	
	sf::Music musica;
	if (!musica.openFromFile("music\\game.ogg"))
	{
	    std::cout << "Error: No se pudo cargar el archivo." << std::endl;
	    return;
	}
	musica.setVolume(20);
	musica.setLoop(true);
	musica.play();
	
    do{
        presenta_menu(x, y);
        op = scroll_menu(x, y, 4);
        system("cls");
        switch(op)
        {
            case 1:
                printf("INICIAR JUEGO\n");
                musica.stop();
                musica2.play();
                memset(listas, 0, sizeof(listas));
                MakeTable();
                playgame();
                musica2.stop();
                musica.play();
                break;

            case 2:
                printf("INSTRUCCIONES\n\n");
                printf("========================================\n");
                printf("  Controles del juego\n");
                printf("========================================\n");
                printf("  Flechas      Mover seleccion\n");
                printf("  ENTER        Tomar / dejar bola\n");
                printf("  ESC          Salir al menu\n");
                printf("========================================\n");
                printf("\nPresiona cualquier tecla para volver...");
                getch();
                break;

            case 3:
            {
                float score;
                double tiempo;
                tiempo = obtenerTiempo();
                printf("ESTADISTICAS\n\n");
                printf("========================================\n");
                printf("  Vasos completos : %d\n", g_vasosLlenos);
                printf("  Movimientos     : %d\n", g_movimientos);
                printf("  Tiempo          : %.2f s\n", tiempo);
                score = (g_vasosLlenos * 1000) - (g_movimientos * 5) - (float)(tiempo * 2);
                if(score < 0) score = 0;
                printf("----------------------------------------\n");
                printf("  PUNTAJE FINAL   : %.2f\n", score);
                printf("========================================\n");
                printf("  TOP 3 MEJORES\n");

                    int cont = 0;
                    printf(" SCORE  NOMBRE\n");
                    enordenDescTopN(g_raizScore, &cont, 3);

                printf("========================================\n");
                printf("\nPresiona ESC para regresar al menu...\n");
                while (getch() != ESC);
            }
            break;

            case 4:
                printf("SALIENDO DEL JUEGO...\n");
            break;
        }
        if(op != 4)
            getch();
    }while(op != 4);
}

void presenta_menu(int posX, int posY)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

    system("cls");

    /* marco del menu */
    cuadro(posX - 6, posY - 4, 30, 10, 11);
    
    /* titulo */
    SetConsoleTextAttribute(h, 14);
    gotoxy(posX - 1, posY - 3);
    printf("MENU PRINCIPAL");
    
    /* opciones */
    SetConsoleTextAttribute(h, 7);
    gotoxy(posX, posY + 0); printf("   INICIAR JUEGO   ");
    gotoxy(posX, posY + 1); printf("   INSTRUCCIONES   ");
    gotoxy(posX, posY + 2); printf("   ESTADISTICAS    ");
    gotoxy(posX, posY + 3); printf("   SALIR DEL JUEGO ");
    
    SetConsoleTextAttribute(h, 7);
}

int scroll_menu(int PosX, int PosY, int cantOPc)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    char tecla = 0;
    int op = 1;
    
    do
    {
        /* repinta todas las opciones con el estilo actual */
        for(int i = 1; i <= cantOPc; i++)
        {
            if(i == op)
                SetConsoleTextAttribute(h, 11); /* opcion seleccionada */
            else
                SetConsoleTextAttribute(h, 7); /* opcion normal */
            
            gotoxy(PosX, PosY + (i - 1));
            switch(i)
            {
                case 1: printf(" > INICIAR JUEGO   ");   break;
                case 2: printf(" > INSTRUCCIONES   ");   break;
                case 3: printf(" > ESTADISTICAS    ");   break;
                case 4: printf(" > SALIR DEL JUEGO ");   break;
            }
        }
        
        tecla = getch();
        
        if(tecla == DOWN && op < cantOPc)
            op++;
        else if(tecla == UP && op > 1)
            op--;
        mciSendString("play option from 0", NULL, 0, NULL);
    }while(tecla != ESC && tecla != ENTER);
    
    SetConsoleTextAttribute(h, 7);
    return op;
}

