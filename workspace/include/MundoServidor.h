// Mundo.h: interface for the CMundo class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_)
#define AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_

#include <vector>
#include <string>
#include "Plano.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Esfera.h"
#include "Raqueta.h"
#include "DatosMemCompartida.h" //incluimos nuevo fichero 
#include <pthread.h>

#include "Socket.h"

class CMundoServidor  
{
public:
	void Init();
	CMundoServidor();
	virtual ~CMundoServidor();	
	
	void InitGL();	
	void OnKeyboardDown(unsigned char key, int x, int y);
	void OnTimer(int value);
	void OnDraw();	
        
        //P4
        int fd_pos;
        int fd_teclas;
        pthread_t hid1;
        void GestionaConexiones();
        void RecibeComandosJugador(int indice);
        //void RecibeComandosJugador();
        
        //P5- comunicacion con sockets
        Socket servidor;
        //Socket conexion;
        //parte2 de la P5, tendremos mas conexiones porque hay varios clientes, vectores para guardar nombres y conexiones
        std::vector<Socket> conexiones;
        std::vector<std::string> nombres;
        
        
	int fd_tennis; //descriptor de tenis
	DatosMemCompartida* datos; //puntero de datos compartidos
	Esfera esfera;
	std::vector<Plano> paredes;
	Plano fondo_izq;
	Plano fondo_dcho;
	Raqueta jugador1;
	Raqueta jugador2;

	int puntos1;
	int puntos2;
};

#endif // !defined(AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_)
