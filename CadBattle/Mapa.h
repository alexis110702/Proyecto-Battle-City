#pragma once
#include "Jugador.h"
#include "Enemigo.h"
#include "Bloque.h"
#include "PowerUp.h"
#include "Proyectil.h"

namespace CadBattle {
	using namespace System::Collections::Generic;

	public ref class Mapa {
	public:
		property int Filas;
		property int Columnas;
		property Jugador^ TanqueJugador;
		property List<Enemigo^>^ Enemigos;
		property List<Bloque^>^ Bloques;
		property List<Proyectil^>^ Proyectiles;
		property List<PowerUp^>^ PowerUps;
		property Bloque^ Base;                     // objetivo a proteger (tambien esta en Bloques)
		property List<int>^ ColumnasAparicion;     // columnas de la fila 0 por donde entran los enemigos
		property int EnemigosPendientes;           // enemigos que aun no han aparecido
		property int TicksAparicion;
		property int TicksPowerUp;
		property int MaxSimultaneos;               // enemigos a la vez en pantalla (depende de la dificultad)

		property int AnchoPx { int get() { return Columnas * Config::Celda; } }
		property int AltoPx { int get() { return Filas * Config::Celda; } }

		Mapa() {
			Filas = Config::Filas;
			Columnas = Config::Columnas;
			Enemigos = gcnew List<Enemigo^>();
			Bloques = gcnew List<Bloque^>();
			Proyectiles = gcnew List<Proyectil^>();
			PowerUps = gcnew List<PowerUp^>();
			ColumnasAparicion = gcnew List<int>();
			EnemigosPendientes = 0;
			TicksAparicion = 30;
			TicksPowerUp = 450;
			MaxSimultaneos = Config::MaxEnemigosSimultaneos;
		}
	};
}
