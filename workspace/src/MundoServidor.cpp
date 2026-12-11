// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoServidor.h"
#include "glut.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

//librerias sacadas de logger para leer las funciones de open read y write, etc

#include <fcntl.h> 
#include <unistd.h>
#include <cstdio>
#include <sys/stat.h>
#include <sys/mman.h> // Funciones y constantes de mmap
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

// funcion q ejecutara el hilo
    /*
    void* hilo_comandos(void* d)
        {
           CMundoServidor* p = (CMundoServidor*) d;
             p->RecibeComandosJugador();
              return NULL;
          }
      */
    //adaptamos la funcion para que cada uno tenga su hilo
    struct DatosHilo
      {
        CMundoServidor* mundo;
        int indice;
      };

    void* hilo_comandos(void* d)
      {
        DatosHilo* datos = (DatosHilo*) d;

        datos->mundo->RecibeComandosJugador(datos->indice);

        delete datos;
        return NULL;
      }
 //funcion del enunciado para la gestion de conexiones
    void* hilo_conexiones(void* d)
        {
          CMundoServidor* p = (CMundoServidor*) d;
            p->GestionaConexiones();
             return NULL;
        }
          
CMundoServidor::CMundoServidor()
{
	Init();
}

CMundoServidor::~CMundoServidor()
{
	//cerramos FIFO y completamos el cto
	close (fd_tennis); 
	// P4
	//close (fd_pos);
	//unlink ("FIFO_pos");
}

void CMundoServidor::InitGL()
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
void CMundoServidor::OnDraw()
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

void CMundoServidor::OnTimer(int value)
{	
	jugador1.Mueve(0.025f);
	jugador2.Mueve(0.025f);
	esfera.Mueve(0.025f);
	int i;
	//como en el read de la FIFO, espacio donde se guarda el msj que enivaremos al logger
	char buffer[1024];
	for(i=0;i<paredes.size();i++)
	{
		paredes[i].Rebota(esfera);
		paredes[i].Rebota(jugador1);
		paredes[i].Rebota(jugador2);
	}

	jugador1.Rebota(esfera);
	jugador2.Rebota(esfera);
	if(fondo_izq.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=2+2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=2+2*rand()/(float)RAND_MAX;
		puntos2++;
		
		//Contador de puntos y write de tuberia
		// Guardamos en el  buffer el mensaje que enviaremos  al logger a traves de la FIFO
		sprintf(buffer, "Jugador 2 marca 1 punto, lleva %d puntos\n", puntos2);
		write(fd_tennis,buffer, strlen(buffer)+1); // no ponemos 1024 pq no sabemos cuanto ocupa el buffer realmente, entonces usamos el strlen(buffer)

		//Cuando J2 llega a 3 ptos se termina el programa
		if (puntos2==5){
		  exit(0);
		}
	}

	if(fondo_dcho.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=-2-2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=-2-2*rand()/(float)RAND_MAX;
		puntos1++;

		//Contador y write
		sprintf(buffer, "Jugador 1 marca 1 punto, lleva %d puntos\n", puntos1);
		write(fd_tennis, buffer, strlen(buffer)+1); //añadimos el +1 para q no genere basura, y nos imprima el /0
		//write(fd_tennis, buffer, 1024);
		
		if (puntos1==5){
		  exit(0);
		}
	}

        //P4- calculos de posiciones
      char cad[200];

      sprintf(cad,"%f %f %f %f %f %f %f %f %f %f %d %d", 
              esfera.centro.x,
              esfera.centro.y,      
              jugador1.x1, 
              jugador1.y1,
              jugador1.x2,
              jugador1.y2,
              jugador2.x1,
              jugador2.y1,
              jugador2.x2,
              jugador2.y2,
              puntos1,
              puntos2);

        //write(fd_pos, cad, strlen(cad) + 1);
        
        //para una conexion
       //conexion.Send(cad, strlen(cad)+1);
       
       for (int i = 0; i < conexiones.size(); i++)
          {
            conexiones[i].Send(cad, strlen(cad) + 1);
          }   
}

void CMundoServidor::OnKeyboardDown(unsigned char key, int x, int y)
{
	switch(key)
	{
//	case 'a':jugador1.velocidad.x=-1;break;
//	case 'd':jugador1.velocidad.x=1;break;
	case 's':jugador1.velocidad.y=-4;break;
	case 'w':jugador1.velocidad.y=4;break;
	case 'l':jugador2.velocidad.y=-4;break;
	case 'o':jugador2.velocidad.y=4;break;

	}
}

void CMundoServidor::Init()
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
	fd_tennis=open("FIFO", O_WRONLY); //al reves q en el logger, ya q alli se lee y aqui se escribe
        /*
	//Proyeccion del fichero en memoria para el bot
	int fd_bot;
	fd_bot= open("datos.datos",O_RDWR|O_CREAT, 0666);

	ftruncate(fd_bot, sizeof(DatosMemCompartida)); //damos al fichero tamaño necesario 

	datos=(DatosMemCompartida*)mmap(NULL, sizeof(DatosMemCompartida), PROT_READ | PROT_WRITE, MAP_SHARED, fd_bot,0); //proyectamos y usamo un cast para convertir la dir q devuelve mmap en un puntero de tipo DatoMem
	
      //cerramos descriptor de fichero
	close(fd_bot);
	*/
	/*
      //P4-apertura de FIFO de cliente servidor
        mkfifo("FIFO_pos", 0666);
      //instruccion de enunciado, creacion de hilo
        fd_pos=open("FIFO_pos",O_WRONLY);
        pthread_create(&hid1, NULL, hilo_comandos, this);  
        */
        
        //P5- Inicializar socket del servidor
        char ip[] = "127.0.0.1";
        int puerto =5000;
        servidor.InitServer(ip, puerto);
        
        //espera a q se conecta un cliente, con solo un cliente
        /*conexion= servidor.Accept();
        char nombre [100]={};
        conexion.Receive(nombre, sizeof(nombre)-1); //quita el valor \0
        printf("Cliente conectado: %s\n", nombre);
        pthread_create(&hid1, NULL, hilo_comandos, this);
        */
        
        //para varios clientes generamos los hilos
        pthread_create(&hid1, NULL, hilo_conexiones, this);
        
        
}

void CMundoServidor::RecibeComandosJugador(int indice)
{
    //fd_teclas = open("FIFO_teclas", O_RDONLY);


     while (1) {
            
            char cad[100];
            //read(fd_teclas, cad, sizeof(cad));
            
            //una sola conexion
            //conexion.Receive(cad, sizeof(cad)-1);
            
            //para varias conexiones
            conexiones[indice].Receive(cad, sizeof(cad)-1);
            unsigned char key;
            sscanf(cad,"%c",&key);
            /*
            if(key=='s')jugador1.velocidad.y=-4;
            if(key=='w')jugador1.velocidad.y=4;
            if(key=='l')jugador2.velocidad.y=-4;
            if(key=='o')jugador2.velocidad.y=4;
            */
            //para q cada servidor use sus teclas
            if (indice == 0)
              {
                 if (key == 's') jugador1.velocidad.y = -4;
                 if (key == 'w') jugador1.velocidad.y = 4;
              }
            else if (indice == 1)
             {
               if (key == 'l') jugador2.velocidad.y = -4;
              if (key == 'o') jugador2.velocidad.y = 4;
              }
      }
    //close(fd_teclas);
}

void CMundoServidor::GestionaConexiones()
{
    while (1)  //mantiene el server esperando nuevas conexiones
    {
        Socket conexion = servidor.Accept();  //espera a q se conecte el cliente y devuelve socket

        char nombre[100] = {};
        conexion.Receive(nombre, sizeof(nombre) - 1); //recibe el nombre

        conexiones.push_back(conexion);  //guarda el socket en el vector
        nombres.push_back(nombre);       //guarda nombres en el vector

        printf("Cliente conectado: %s\n", nombre);
        
        // Crear un hilo para este cliente
        int indice = conexiones.size() - 1;  //2 clientes -1, indice 1, que seria el ultimo cliente

        DatosHilo* datos = new DatosHilo; //creacion de datos hilo
        datos->mundo = this;      //guarda objeto de mundoservidor y sabe en q server trabaja
        datos->indice = indice;

        pthread_t hilo; //creacion de hilo
        pthread_create(&hilo, NULL, hilo_comandos, datos); //ejecutaa instruccion para ejecutar hilo_comandos
        pthread_detach(hilo); //libera el hilo caundo acaba 
    }
}

