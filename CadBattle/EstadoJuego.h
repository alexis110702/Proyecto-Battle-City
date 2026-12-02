#pragma once
#include "Enumeraciones.h"

namespace CadBattle {
	public ref class EstadoJuego {
	public:
		property int Nivel;
		property int Puntuacion;
		property ResultadoJuego Resultado;
		property int TicksFin;      // ticks transcurridos desde que termino la partida o el nivel
		property int Destruidos;    // enemigos destruidos en el nivel actual
		property int PuntosInicioNivel;   // puntuacion al empezar el nivel (para el resumen)
		property NivelDificultad Dificultad;
		property int Combo;         // destrucciones encadenadas
		property int TicksCombo;    // tiempo que queda para seguir el combo
		property int MejorCombo;    // mejor combo del nivel

		EstadoJuego(int nivel) {
			Nivel = nivel;
			Puntuacion = 0;
			Resultado = ResultadoJuego::EnCurso;
			TicksFin = 0;
			Destruidos = 0;
			PuntosInicioNivel = 0;
			Dificultad = NivelDificultad::Normal;
			Combo = 0;
			TicksCombo = 0;
			MejorCombo = 0;
		}
	};
}
