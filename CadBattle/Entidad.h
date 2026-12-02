#pragma once
#include "Config.h"

namespace CadBattle {
	/// Clase base de todo lo que existe en el mapa: posicion (en pixeles),
	/// tamano, estado activo y la capacidad de interactuar (interseccion) con otras entidades.
	public ref class Entidad {
	public:
		property int X;
		property int Y;
		property int Ancho;
		property int Alto;
		property bool Activo;

		Entidad() {
			X = 0; Y = 0;
			Ancho = Config::Celda; Alto = Config::Celda;
			Activo = true;
		}
		Entidad(int x, int y) {
			X = x; Y = y;
			Ancho = Config::Celda; Alto = Config::Celda;
			Activo = true;
		}

		bool Intersecta(int x, int y, int ancho, int alto) {
			return X < x + ancho && X + Ancho > x && Y < y + alto && Y + Alto > y;
		}
		bool Intersecta(Entidad^ otra) {
			return Intersecta(otra->X, otra->Y, otra->Ancho, otra->Alto);
		}
	};
}
