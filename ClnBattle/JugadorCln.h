#pragma once
#include "ObservadorCln.h"

using namespace CadBattle;

namespace ClnBattle {
	/// Comportamiento del tanque controlado por el usuario
	public ref class JugadorCln abstract sealed {
	public:
		/// dir: 0..3 segun la enumeracion Direccion, o -1 si no hay movimiento
		static void Controlar(Mapa^ mapa, int dir, bool dispara, NotificadorJuego^ eventos);
		static void Actualizar(Mapa^ mapa, EstadoJuego^ estado, NotificadorJuego^ eventos);
	private:
		static void Reaparecer(Jugador^ j);
	};
}
