// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoCliente.h"
#include "glut.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

//librerias sacadas de logger para leer las funciones de open read y write, etc

#include <fcntl.h> 
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h> // Funciones y constantes de mmap
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMundoCliente::CMundoCliente()
{
	Init();
}

CMundoCliente::~CMundoCliente()
{
	//cerramos FIFO y completamos el cto
	//close (fd_tennis); 
	//P4
	/*close(fd_pos);
	close(fd_teclas);
        unlink("FIFO_teclas");
        */
}

void CMundoCliente::InitGL()
{
	//Habilitamos las luces, la renderizacion y el color de los materiales
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	
	glMatrixMode(GL_PROJECTION);
	gluPerspective( 40.0, 800/600.0f, 0.1, 150);
}

void print(char *mensaje, int x, int y, float r, float g, float b)
{
	glDisable (GL_LIGHTING);

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT) );

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glColor3f(r,g,b);
	glRasterPos3f(x, glutGet(GLUT_WINDOW_HEIGHT)-18-y, 0);
	int len = strlen (mensaje );
	for (int i = 0; i < len; i++) 
		glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, mensaje[i] );
		
	glMatrixMode(GL_TEXTURE);
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	glEnable( GL_DEPTH_TEST );
}
void CMundoCliente::OnDraw()
{
	//Borrado de la pantalla	
   	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Para definir el punto de vista
	glMatrixMode(GL_MODELVIEW);	
	glLoadIdentity();
	
	gluLookAt(0.0, 0, 17,  // posicion del ojo
		0.0, 0.0, 0.0,      // hacia que punto mira  (0,0,0) 
		0.0, 1.0, 0.0);      // definimos hacia arriba (eje Y)    

	/////////////////
	///////////
	//		AQUI EMPIEZA MI DIBUJO
	char cad[100];
	sprintf(cad,"Jugador1: %d",puntos1);
	print(cad,10,0,1,1,1);
	sprintf(cad,"Jugador2: %d",puntos2);
	print(cad,650,0,1,1,1);
	int i;
	for(i=0;i<paredes.size();i++)
		paredes[i].Dibuja();

	fondo_izq.Dibuja();
	fondo_dcho.Dibuja();
	jugador1.Dibuja();
	jugador2.Dibuja();
	esfera.Dibuja();

	/////////////////
	///////////
	//		AQUI TERMINA MI DIBUJO
	////////////////////////////

	//Al final, cambiar el buffer
	glutSwapBuffers();
}

void CMundoCliente::OnTimer(int value)
{
    char cad[200] = {};

    //read(fd_pos, cad, sizeof(cad) - 1);
    conexion.Receive(cad, sizeof(cad) - 1);
    
        sscanf(cad, "%f %f %f %f %f %f %f %f %f %f %d %d",
            &esfera.centro.x,
            &esfera.centro.y,
            &jugador1.x1,
            &jugador1.y1,
            &jugador1.x2,
            &jugador1.y2,
            &jugador2.x1,
            &jugador2.y1,
            &jugador2.x2,
            &jugador2.y2,
            &puntos1,
            &puntos2);
            
     // Actualizamos las posiciones para el bot
        datos->esfera = esfera;
        datos->raqueta1 = jugador1;

        // Enviamos la accion del bot al servidor
        /*
        if (datos->accion == 1)
            OnKeyboardDown('w', 0, 0);
        else if (datos->accion == -1)
            OnKeyboardDown('s', 0, 0);
          */
    //}
    
    
}

void CMundoCliente::OnKeyboardDown(unsigned char key, int x, int y)
{
	/*switch(key)
	{
//	case 'a':jugador1.velocidad.x=-1;break;
//	case 'd':jugador1.velocidad.x=1;break;
	case 's':jugador1.velocidad.y=-4;break;
	case 'w':jugador1.velocidad.y=4;break;
	case 'l':jugador2.velocidad.y=-4;break;
	case 'o':jugador2.velocidad.y=4;break;

	}*/
    char cad[20];

    sprintf(cad, "%c", key);

    //write(fd_teclas, cad, strlen(cad) + 1);
    conexion.Send(cad, strlen(cad) + 1);
}

void CMundoCliente::Init()
{
	Plano p;
//pared inferior
	p.x1=-7;p.y1=-5;
	p.x2=7;p.y2=-5;
	paredes.push_back(p);

//superior
	p.x1=-7;p.y1=5;
	p.x2=7;p.y2=5;
	paredes.push_back(p);

	fondo_izq.r=0;
	fondo_izq.x1=-7;fondo_izq.y1=-5;
	fondo_izq.x2=-7;fondo_izq.y2=5;

	fondo_dcho.r=0;
	fondo_dcho.x1=7;fondo_dcho.y1=-5;
	fondo_dcho.x2=7;fondo_dcho.y2=5;

	//a la izq
	jugador1.g=0;
	jugador1.x1=-6;jugador1.y1=-1;
	jugador1.x2=-6;jugador1.y2=1;

	//a la dcha
	jugador2.g=0;
	jugador2.x1=6;jugador2.y1=-1;
	jugador2.x2=6;jugador2.y2=1;


        
	//apertura de FIFO en Mundo
	//fd_tennis=open("FIFO", O_WRONLY); //al reves q en el logger, ya q alli se lee y aqui se escribe

	//Proyeccion del fichero en memoria para el bot
	int fd_bot;
	fd_bot= open("datos.datos",O_RDWR|O_CREAT, 0666);

	ftruncate(fd_bot, sizeof(DatosMemCompartida)); //damos al fichero tamaño necesario 

	datos=(DatosMemCompartida*)mmap(NULL, sizeof(DatosMemCompartida), PROT_READ | PROT_WRITE, MAP_SHARED, fd_bot,0); //proyectamos y usamo un cast para convertir la dir q devuelve mmap en un puntero de tipo DatoMem
	
      //cerramos descriptor de fichero
	close(fd_bot);
	/*
      //P4-Abrimos la FIFO para recibir las pos del server
      //teclas se gestionan desde el cliente
        mkfifo("FIFO_teclas", 0666);
        fd_pos = open("FIFO_pos", O_RDONLY);
        fd_teclas = open("FIFO_teclas", O_WRONLY);	
        */
        
        //P5-conexion con el server
        
        char ip[] = "127.0.0.1";
        int puerto = 5000;

        char nombre[100];

        printf("Introduce tu nombre: ");
        scanf("%s", nombre);

        conexion.Connect(ip, puerto);

        conexion.Send(nombre, strlen(nombre) + 1);
        
}
