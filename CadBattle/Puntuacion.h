#pragma once

namespace CadBattle {
	using namespace System;

	/// Un registro del ranking guardado en "puntuaciones.txt"
	public ref class Puntuacion {
	public:
		property String^ Nombre;
		property int Nivel;
		property int Puntos;
		property DateTime Fecha;

		Puntuacion(String^ nombre, int nivel, int puntos, DateTime fecha) {
			Nombre = nombre;
			Nivel = nivel;
			Puntos = puntos;
			Fecha = fecha;
		}
	};
}
