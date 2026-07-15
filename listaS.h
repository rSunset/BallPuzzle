typedef struct
{
    int num;
}info;

typedef struct
{
    int i;
    int j;
    int x;
    int y;
}pos;

struct reg
{
    info dato;
    reg *sig;
};
typedef reg nodo;

const int cantidad = 5;
nodo *listas[FILAS][COLUMNAS] = {NULL};
int altura = (cantidad * 3) + 3;

void ImprimeNodo(int dato, int x, int y);
nodo *crea_nodoCS(int color);
void inserta_inicioCS(nodo **cab, int color);
void recorreCS(nodo *cab, int x, int y, int altura);
pos moverCuadro(int ancho, int alto, int ren, int col, pos post1);
void ImprimirTabla(int x, int y, int altura);
void playgame();
void ChangeColor(pos pos1, pos pos2, int *win);
nodo *GetLastColor(pos post, int flag);
int EsVasoLleno(pos p);
void ActualizaVasosLlenos(void);
void color(int k);

void MakeTable()
{
    srand(time(0));
    const int total = FILAS * (COLUMNAS - 1); 
    int i = 0, j = 0, color[total] = {0}, control[total] = {0}, h = 0, f = 0;
    
    for(h = 1; h <= total; h++)
        color[h - 1] = h;
    
    for(i = 0; i < FILAS; i++)
    {
        for(j = 0; j < COLUMNAS; j++)
        {
            if((i >= (FILAS - 1)) && (j >= (COLUMNAS - FILAS)))
            {
                for(f = 0; f < cantidad; f++)
                {
                    inserta_inicioCS(&listas[i][j], 0);
                }
            }
            else
            {
                for(f = 0; f < cantidad; f++)
                {
                    h = rand()%total;
                    while(control[h] == cantidad)
                    {
                        h = rand()%total;
                    }
                    inserta_inicioCS(&listas[i][j], color[h]);
                    control[h]++;
                }
            }
        }
    }
    return;
}

void ImprimirTabla(int x, int y)
{
    int i = 0, j = 0;
    for(i = 0; i < FILAS; i++)
    {
        for(j = 0; j < COLUMNAS; j++)
        {
            recorreCS(listas[i][j], x, y, altura);
            x += 10;
        }
        y = altura + y + SPCY;
        x = 10;
        if(i == 1)
        {
            x = 70; y = 6;
        }
    }
    x = 10; y = 6;
    return;
}

void recorreCS(nodo *cab, int x, int y, int altura)
{
    nodo *aux = cab;
    int j = 0;
    while(aux != NULL)
    {
        cuadro(x, y + j + 2, 5, 2, 15);
        gotoxy(x + 2, y + j + 3);
        SetConsoleTextAttribute(GetStdHandle (STD_OUTPUT_HANDLE), aux->dato.num);
        printf("%c%c", 219, 219);
        j += 3;
        aux = aux->sig;
    }
    cuadro(x - 1, y - 1, 7, altura, 15);
}

nodo *crea_nodoCS(int color)
{
    nodo *nuevo=NULL;
    nuevo=(nodo*)malloc(sizeof(nodo));
    nuevo->dato.num = color;
    nuevo->sig=NULL;
    return nuevo;
}

void inserta_inicioCS(nodo **cab, int color)
{
    nodo *nuevo = NULL, *aux = *cab;
    nuevo = crea_nodoCS(color);
    nuevo->sig = *cab;
    *cab = nuevo;
}

pos moverCuadro(int ancho, int alto, int ren, int col, pos post1)
{
    int i = post1.i, j = post1.j, x = post1.x, y = post1.y, colorTorre = 10, borrarTorre = 15;
    char tecla = 0;
    pos post;
    nodo *color;
    
    cuadro(x - 1,y - 3,ancho,alto,colorTorre);
    do{
        tecla=getch();
        cuadro(x - 1,y - 3,ancho,alto,borrarTorre);
        switch(tecla)
        {
            case RIGHT:
            	mciSendString("play pass from 0", NULL, 0, NULL);
                if(j<col-1)
                {
                    x=x+ancho+SPCX;    
                    j++;
                }    
            break;
            case LEFT:
            	mciSendString("play pass from 0", NULL, 0, NULL);
                if (j>0)
                {
                x=x-ancho-SPCX;    
                j--;    
                }
            break;
            case UP:
            	mciSendString("play pass from 0", NULL, 0, NULL);
                if (i>0)
                {
                y=y-alto-SPCY;    
                i--;    
                }
            break;
            case DOWN:
            	mciSendString("play pass from 0", NULL, 0, NULL);
                if(i<ren-1)
                {
                    y=y+alto+SPCY;    
                    i++;
                }
                break;
            case ENTER:
                post.i = i;
                post.j = j;
                post.x = x;
                post.y = y;
                color = GetLastColor(post, 0);
                if(color){
                    ImprimeNodo(color->dato.num, x + 1, y - 6);
                }
                else
                    ImprimeNodo(16, x + 1, y - 6);
                return post;
            break;
            case ESC:
            	mciSendString("play bad from 0", NULL, 0, NULL);
                 post.i = -1;
                 post.j = -1;
                 return post;
            break;
        }
        cuadro(x - 1,y - 3, ancho, alto, colorTorre);
    }while(tecla!=ESC);
}

void ImprimeNodo(int dato, int x, int y)
{
    if(dato != 16)
    {
        cuadro(x, y, 5, 2, 15);
        gotoxy(x + 2, y + 1);
        SetConsoleTextAttribute(GetStdHandle (STD_OUTPUT_HANDLE), dato);
        printf("%c%c", 219, 219);
        SetConsoleTextAttribute(GetStdHandle (STD_OUTPUT_HANDLE), 15);
    }
}

void playgame()
{
    int  x = 10, y = 6, width = 7, win = 0;
    pos pos1;
    pos pos2;
    
    pos2.i = 0;
    pos2.j = 0;
    pos2.x = 10;
    pos2.y = 6;

    startScore();

    do
    {
        system("cls");
        ImprimirTabla(x, y);
        printf("\nMovimientos: %d   Vasos llenos: %d   Tiempo: %.1f s\n",
            g_movimientos, g_vasosLlenos, obtenerTiempo());
        printf("Selecciona vaso origen\n");
        pos1 = moverCuadro(width, altura, FILAS, COLUMNAS, pos2);
        if(pos1.i == -1)
            return;
        mciSendString("play pick from 0", NULL, 0, NULL);
        pos2 = moverCuadro(width, altura, FILAS, COLUMNAS, pos1);
        if(pos2.i == -1)
            return;
        mciSendString("play drop from 0", NULL, 0, NULL);
        ChangeColor(pos1, pos2, &win);    
    }while(win != 1);
}

int EsVasoLleno(pos p)
{
    nodo *aux = listas[p.i][p.j];
    int colorAnterior = -1;
    int contador = 0;

    while (aux != NULL)
    {
        if (aux->dato.num == 0)
            return 0;

        if (colorAnterior == -1)
            colorAnterior = aux->dato.num;

        if (aux->dato.num != colorAnterior)
            return 0;

        contador++;
        aux = aux->sig;
    }

    if (contador == cantidad)
        return 1;

    return 0;
}

void ActualizaVasosLlenos(void)
{
    int i, j;
    int llenos = 0;
    pos p;

    for (i = 0; i < FILAS; i++)
    {
        for (j = 0; j < COLUMNAS; j++)
        {
            p.i = i;
            p.j = j;

            if (EsVasoLleno(p))	
                llenos++;
        }
    }
	if(g_vasosLlenos < llenos)
		mciSendString("play tower from 0", NULL, 0, NULL);
    g_vasosLlenos = llenos;
}

void ChangeColor(pos pos1, pos pos2, int *win)
{
    if (pos1.i == pos2.i && pos1.j == pos2.j) {
    	mciSendString("play error from 0", NULL, 0, NULL);
        system("cls");
        color(14);
        gotoxy(28, 5); printf("?! PERO SI ES EL MISMO !?");
        color(15);
        gotoxy(35, 8);  printf("|            |");
        gotoxy(35, 9);  printf("|            |");
        gotoxy(35, 10); printf("|            |");
        gotoxy(35, 11); printf("|            |");
        gotoxy(35, 12); printf("\\____________/");
        color(10);
        gotoxy(22, 10); printf("ORIGEN >>>>"); 
        color(12);
        gotoxy(50, 10); printf("<<<< DESTINO"); 
        color(11);
        gotoxy(25, 14); 
        printf("Coords detectadas: [ Fila:%d | Col:%d ]", pos1.i, pos1.j);
        color(7);
        gotoxy(22, 16); printf("No puedes mover el contenido al mismo lugar.");
        gotoxy(30, 18); printf("Presiona cualquier tecla...");
        getch();
        return;
    }

    nodo *srcRunner = listas[pos1.i][pos1.j];
    while(srcRunner != NULL && srcRunner->dato.num == 0) {
        srcRunner = srcRunner->sig;
    }
    if(srcRunner == NULL) {
    	mciSendString("play error from 0", NULL, 0, NULL);
        system("cls");
        color(14);
        gotoxy(30, 5); printf("... (eco) ... (eco) ...");
        color(8);
        gotoxy(35, 8);  printf("|            |");
        gotoxy(35, 9);  printf("|            |");
        color(15);
        gotoxy(35, 10); printf("|      ?     |"); 
        color(8);
        gotoxy(35, 11); printf("|            |");
        gotoxy(35, 12); printf("\\____________/");
        color(11);
        gotoxy(20, 10); printf("Intento de sacar ->");
        color(12);
        gotoxy(50, 10); printf("<- Nada que tomar");
        color(15);
        gotoxy(22, 15); printf("Error: El vaso de origen esta vacio.");
        color(7);
        gotoxy(24, 17); printf("Selecciona un vaso que tenga contenido.");
        gotoxy(30, 19); printf("Presiona cualquier tecla...");
        getch();
        return;
    }

    int colorAMover = srcRunner->dato.num;
    int cantidadEnOrigen = 0;
    nodo *tempSrc = srcRunner;
    while(tempSrc != NULL && tempSrc->dato.num == colorAMover) {
        cantidadEnOrigen++;
        tempSrc = tempSrc->sig;
    }
    nodo *dstRunner = listas[pos2.i][pos2.j];
    int espaciosVacios = 0;
    nodo *primerColorDestino = NULL;

    nodo *tempDst = dstRunner;
    while(tempDst != NULL) {
        if(tempDst->dato.num == 0) {
            espaciosVacios++;
        } else {
            primerColorDestino = tempDst;
            break;
        }
        tempDst = tempDst->sig;
    }

    if(espaciosVacios == 0) {
    	mciSendString("play error from 0", NULL, 0, NULL);
        system("cls");
        color(15);
        gotoxy(30, 8);  printf("|            |");
        gotoxy(30, 9);  printf("|            |");
        gotoxy(30, 10); printf("|            |");
        gotoxy(30, 11); printf("|            |");
        gotoxy(30, 12); printf("\\____________/");
        color(11);
        gotoxy(31, 8);  printf("~~~~~~~~~~~~");
        gotoxy(31, 9);  printf("::::::::::::");
        gotoxy(31, 10); printf("::::::::::::");
        gotoxy(31, 11); printf("::::::::::::");
        gotoxy(31, 12); printf("____________");
        color(12);
        gotoxy(28, 6);  printf("  _  _  _  _  _  _  _  _  _ ");
        gotoxy(28, 14); printf("    !! VASO LLENO !! :(    ");
        color(15);
        gotoxy(30, 16); printf("Presiona cualquier tecla...");
        getch();
        return;
    }

    if(primerColorDestino != NULL && primerColorDestino->dato.num != colorAMover) {
    	mciSendString("play error from 0", NULL, 0, NULL);
        system("cls");
        color(12);
        gotoxy(30, 5); printf("  /!\\  ERROR DE MEZCLA  /!\\");
        color(colorAMover); 
        gotoxy(36, 8); printf("  [   ]  <-- Tu ficha");
        gotoxy(36, 9); printf("  [___]  ");
        color(15);
        gotoxy(39, 10); printf("  X  ");
        color(primerColorDestino->dato.num); 
        gotoxy(36, 11); printf("  [   ]  <-- Base distinta");
        gotoxy(36, 12); printf("  [___]  ");
        color(14);
        gotoxy(20, 15); printf(">> Regla: Solo puedes colocarlo sobre el mismo color <<");
        color(7);
        gotoxy(30, 18); printf("Presiona cualquier tecla...");
        getch();
        return;
    }

    int mover = (cantidadEnOrigen < espaciosVacios) ? cantidadEnOrigen : espaciosVacios;

    tempSrc = srcRunner; 
    for(int k = 0; k < mover; k++) {
        tempSrc->dato.num = 0;
        tempSrc = tempSrc->sig;
    }

    int saltarCeros = espaciosVacios - mover;
    
    tempDst = listas[pos2.i][pos2.j];

    for(int k = 0; k < saltarCeros; k++) {
        tempDst = tempDst->sig;
    }

    for(int k = 0; k < mover; k++) {
        tempDst->dato.num = colorAMover;
        tempDst = tempDst->sig;
    }

    ActualizaVasosLlenos();
    g_movimientos++;

    if (g_vasosLlenos == 8) {   
        float score;
        double tiempo;
        char nombre[32];

        tiempo = obtenerTiempo();
        score = (g_vasosLlenos * 1000) - (g_movimientos * 5) - (float)(tiempo * 2);
        if (score < 0) score = 0;

        system("cls");
        mciSendString("play win from 0", NULL, 0, NULL);
        color(14);
        gotoxy(30, 3); printf("      ___________      ");
        gotoxy(30, 4); printf("     '._==_==_=_.'     ");
        gotoxy(30, 5); printf("     .-\\:      /-.     ");
        gotoxy(30, 6); printf("    | (|:.     |) |    ");
        gotoxy(30, 7); printf("     '-|:.     |-'     ");
        gotoxy(30, 8); printf("       \\::.    /      ");
        gotoxy(30, 9); printf("        '::. .'        ");
        gotoxy(30, 10);printf("          ) (          ");
        gotoxy(30, 11);printf("        _.' '._        ");
        gotoxy(30, 12);printf("       `\"\"\"\"\"\"\"`       ");
        color(10);
        gotoxy(26, 14); printf("   HAZ GANADO HERMANITO :)   ");
        color(15);
        gotoxy(28, 16); printf("+-----------------------+");
        gotoxy(28, 17); printf("| Vasos Llenos : ");
        color(11); printf("%-6d", g_vasosLlenos);
        color(15); printf(" |");
        gotoxy(28, 18); printf("| Movimientos  : ");
        color(11); printf("%-6d", g_movimientos);
        color(15); printf(" |");
        gotoxy(28, 19); printf("| Tiempo Total : ");
        color(11); printf("%-6.2fs", obtenerTiempo());
        color(15); printf("|");
        gotoxy(28, 20); printf("+-----------------------+");

        /* pedir nombre y guardar score en ABB y archivo */
        color(11);
        gotoxy(25, 22); printf("Ingresa tu nombre: ");
        scanf("%31s", nombre);

        guardarScore((int)score, nombre);
        guardarTop3EnArchivo();

        (*win) = 1;
        color(7);
        gotoxy(25, 24); printf("Presiona cualquier tecla para salir...");
        getch();
        return;   
    }
}

nodo *GetLastColor(pos post, int flag)
{
    nodo *ult = NULL, *ant = NULL;
    for(ult = listas[post.i][post.j], ant = listas[post.i][post.j]; ult != NULL && ult->dato.num == 0; ult = ult->sig)
        ant = ult;
    if(flag == 0)
        return ult;
    else
        return ant;
}

void color(int k) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), k);
}

