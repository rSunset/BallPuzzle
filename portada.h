void mainPortada();
void portada();
void leerImagen(char nomArch[30], int **img, int f, int c);
void mostrarImagen(int **img, int f, int c, int PosX, int PosY);
void restaurarFondo(int **imgFondo, int x, int y, int filas, int columnas);

void mainPortada()
{
	portada();
}

void portada()
{
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
    SMALL_RECT windowSize = {0, 0, 200, 30}; // Ancho 80, Alto 50
    SetConsoleWindowInfo(wHnd, TRUE, &windowSize);
    
    // Aumentar el buffer interno también
    COORD bufferSize = {80, 60};
    SetConsoleScreenBufferSize(wHnd, bufferSize);
	
	int ***img = NULL, ***img2 = NULL, **img3 = NULL,  fcol = 96, ffil = 72, deep = 9, mess[9][2] = {{29, 15}, {28, 16}, {28, 12}, {30, 11}, {29, 15}, {27, 17}, {27, 15}, {30, 12}, {27, 13}}, x = 10, y = 0, tecla = 0;	
	int lastFilas = 0, lastCols = 0;
	
	//Ubicacion de los archivos de ida
	char nomArch[9][30] = {
		"walkman/walkman.txt",
		"walkman/walkman2.txt",
		"walkman/walkman3.txt",
		"walkman/walkman4.txt",
		"walkman/walkman5.txt",
		"walkman/walkman6.txt",
		"walkman/walkman7.txt",
		"walkman/walkman8.txt",
		"walkman/walkman9.txt"
	};
	
	//Ubicacion de los archivos de regreso
	char nomArch2[9][30] = {
		"walkmanInv/walkman.txt",
		"walkmanInv/walkman2.txt",
		"walkmanInv/walkman3.txt",
		"walkmanInv/walkman4.txt",
		"walkmanInv/walkman5.txt",
		"walkmanInv/walkman6.txt",
		"walkmanInv/walkman7.txt",
		"walkmanInv/walkman8.txt",
		"walkmanInv/walkman9.txt"
	};
	
	char nomArch3[30] = "fondo.txt";
	//Reservar memoria para imagenes de ida
	int k = 0, i = 0;
	img=(int ***)malloc(deep * sizeof(int**));
	for(k =  0; k < deep; k++)
	{
		int filas = mess[k][0];
		int columnas = mess[k][1];
		img[k]=(int **)malloc(filas * sizeof(int*));
		for(i = 0; i < filas; i++)
		{
			img[k][i]=(int *)malloc(columnas * sizeof(int));
		}
	}
	
	//Reservar memoria para imagenes de vuelta
	img2=(int ***)malloc(deep * sizeof(int**));
	for(k =  0; k < deep; k++)
	{
		int filas = mess[k][0];
		int columnas = mess[k][1];
		img2[k]=(int **)malloc(filas * sizeof(int*));
		for(i = 0; i < filas; i++)
		{
			img2[k][i]=(int *)malloc(columnas * sizeof(int));
		}
	}
	
	img3 = (int **)malloc(ffil * sizeof(int*));
	for(i = 0; i < ffil; i++)
	{
		img3[i]=(int *)malloc(fcol * sizeof(int));
	}
	leerImagen(nomArch3, img3, ffil, fcol);
	
	//Recuperar imagenes de ida de los archivos
	for(i = 0; i < deep; i++)
	{
		int filas = mess[i][0];
		int columnas = mess[i][1];
		leerImagen(nomArch[i], img[i], filas, columnas);
	}
	
	//Recuperar imagenes de regreso de los archivos
	for(i = 0; i < deep; i++)
	{
		int filas = mess[i][0];
		int columnas = mess[i][1];
		leerImagen(nomArch2[i], img2[i], filas, columnas);
	}
	
	system("cls");
    mostrarImagen(img3, ffil, fcol, 0, 0);
    lastFilas = mess[0][0];
    lastCols = mess[0][1];
	
	do
    {
        for(i = 0; i < deep; i++)
        {

            if (x > 0 || i > 0) {
                 restaurarFondo(img3, x, y, lastFilas, lastCols);
            }
            
            x += 10;
            int filas = mess[i][0];
            int columnas = mess[i][1];
            
            mostrarImagen(img[i], filas, columnas, x, y);
            lastFilas = filas;
            lastCols = columnas;

            if(kbhit()) tecla = getch();
            if(tecla == 13) goto marca;
            
            Sleep(200);
        }

        for(i = 0; i < deep; i++)
        {
            restaurarFondo(img3, x, y, lastFilas, lastCols);
            x -= 10;
            int filas = mess[i][0];
            int columnas = mess[i][1];
            
            mostrarImagen(img2[i], filas, columnas, x, y);
            lastFilas = filas;
            lastCols = columnas;

            if(kbhit()) tecla = getch();
            if(tecla == 13) goto marca;
            
            Sleep(200);
        }
        
        marca:;
    } while(tecla != 13);
    
	//Liberar memoria img1
	for(i = 0; i < deep; i++)
	{
		int filas = mess[i][0];
		for(k = 0; k < filas; k++)
		{
			free(img[i][k]);
		}
		free(img[i]);
	}
	free(img);
	
	//Liberar memoria img2
	for(i = 0; i < deep; i++)
	{
		int filas = mess[i][0];
		for(k = 0; k < filas; k++)
		{
			free(img2[i][k]);
		}
		free(img2[i]);
	}
	free(img2);
}

void leerImagen(char nomArch[30], int **img, int f, int c)
{
	FILE *arch=NULL;
	int i = 0, j = 0;
	arch=fopen(nomArch, "r");
	if(arch)
	{
		for(i = 0; i < f; i++)
			for(j = 0; j < c; j++)
			{
				if(j == (c - 1))
					fscanf(arch, "%d\n", &img[i][j]);
				else
					fscanf(arch, "%d\t", &img[i][j]);
			}
		fclose(arch);
	}	
}
void mostrarImagen(int **img, int f, int c, int PosX, int PosY)
{
	HANDLE h = GetStdHandle ( STD_OUTPUT_HANDLE );
	int i, j, x, y;
	
	for(i=0, y = PosY;i<f;i++, y++)
	{
		for(j=0, x = PosX;j<c;j++, x += 2)
		{
			if(img[i][j] != 13)
			{
				SetConsoleTextAttribute(h,img[i][j]);
				gotoxy(x, y);
				printf("%c%c", 219, 219);
			}
		}
	}	
}

void restaurarFondo(int **imgFondo, int x, int y, int filas, int columnas)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    int i, j;

    for(i = 0; i < filas; i++)
    {
        for(j = 0; j < columnas; j++)
        {
            int pantallaX = x + (j * 2);
            int pantallaY = y + i;
            int fondoY = pantallaY;
            int fondoX = pantallaX / 2;

            if (fondoY >= 0 && fondoY < 72 && fondoX >= 0 && fondoX < 96) 
            {
                int color = imgFondo[fondoY][fondoX];
                SetConsoleTextAttribute(h, color);
                gotoxy(pantallaX, pantallaY);
                printf("%c%c", 219, 219);
            }
        }
    }
}
