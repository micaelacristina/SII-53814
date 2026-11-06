#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "DatosMemCompartida.h"
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(int argc,char* argv[])
{
	int i;
	DatosMemCompartida* datos; // punteero de memoria compartida
	int fd;
	
	fd=open("datos.datos", O_RDWR); //se abre el fichero de los datos
	if (fd == -1)
	{
		perror("Error al abrir el archivo"); 
		return 1;
	}

	datos= (DatosMemCompartida*)mmap(NULL, sizeof(*datos), PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);//proyectamos en memoria la lectura y escritura
										//para q bot pueda utilizar los datos y coger los de la raqueta y pelota
	
	if (datos == MAP_FAILED)
	{
		perror("Error en la proyeccion mmap"); 
		return 1;
	}
	close(fd);

	while(1)
	{
		usleep(25000); //espera 25 ms antes de comprobar las posiciones
		// Comprobar la pos de pelota, comparar con la  de la raqueta y finalmente decide si sube/ baja o  se queda quieta
		float diferencia=datos->esfera.centro.y -((datos->raqueta1.y1 + datos->raqueta1.y2)/2);
		
		
           if (datos->esfera.centro.x < 0) {  //quiero q no se mueva si no se acerca la pelota, para ello comparamos si el centro en una pos 0 para q a partir de ahi se mueva
                  if (diferencia > 0.3) {
                      datos->accion = 1;
                      }
                  else if (diferencia < -0.3){
                      datos->accion =-1;
                      }
               /* if (datos->esfera.centro.y > ((datos->raqueta1.y1 + datos->raqueta1.y2)/2)+0.5)
                  datos->accion = 1; //comparamos el centro de la raqueta con la pelota, en este caso SUBIREMOS LA RAQUETA para darle a la pelota
        
                else if (datos->esfera.centro.y < ((datos->raqueta1.y1 + datos->raqueta1.y2)/2)-0.5)
                  datos->accion = -1;*/
                else
                  datos->accion = 0;
		// dat->jugador, por ejemplo, accede al identificador del jugador
	      }
	      else {
                   // La pelota se aleja de la raqueta
                    datos->accion = 0;
                   }  
	}
	return 0;
}
