#pragma once
#include "Entidad.h"
#include "Enumeraciones.h"

namespace CadBattle {
	public ref class Tanque : public Entidad {
	public:
		property Direccion Dir;
		property int Velocidad;        // velocidad efectiva (incluye power-ups)
		property int VelocidadBase;
		property int Capacidad;        // maximo de proyectiles simultaneos (capacidad de disparo)
		property int CapacidadBase;
		property int Recarga;          // ticks entre disparos
		property int Enfriamiento;     // ticks que faltan para poder disparar
		property EstadoTanque Estado;  // estado de vida
		property int Vidas;
		property int Resistencia;      // impactos que soporta antes de explotar
		property int FrameExplosion;
		property int TicksEscudo;      // power-up de resistencia
		property int TicksVelocidad;   // power-up de velocidad
		property int TicksDisparo;     // power-up de disparo

		Tanque(int x, int y, Direccion dir, int velocidad) : Entidad(x, y) {
			Dir = dir;
			Velocidad = velocidad;
			VelocidadBase = velocidad;
			Capacidad = 1;
			CapacidadBase = 1;
			Recarga = 20;
			Enfriamiento = 0;
			Estado = EstadoTanque::Vivo;
			Vidas = 1;
			Resistencia = 1;
			FrameExplosion = 0;
			TicksEscudo = 0;
			TicksVelocidad = 0;
			TicksDisparo = 0;
		}
	};
}
