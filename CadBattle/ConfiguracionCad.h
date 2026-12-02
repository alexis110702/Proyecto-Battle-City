#pragma once
#include "Enumeraciones.h"

namespace CadBattle {
	using namespace System;

	/// Preferencias del jugador que se recuerdan entre sesiones
	public ref class Preferencias {
	public:
		property NivelDificultad Dificultad;
		property bool SonidoActivo;

		Preferencias() {
			Dificultad = NivelDificultad::Normal;
			SonidoActivo = true;
		}
	};

	/// Acceso a datos: guarda y lee "configuracion.txt"  (formato: dificultad;sonido)
	public ref class ConfiguracionCad abstract sealed {
	public:
		static Preferencias^ Leer();
		static void Guardar(Preferencias^ p);
	private:
		static String^ Ruta();
	};
}
