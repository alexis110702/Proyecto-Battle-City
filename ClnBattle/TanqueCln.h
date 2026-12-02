#pragma once

using namespace CadBattle;

namespace ClnBattle {
	/// Reglas comunes a todos los tanques (jugador y enemigos)
	public ref class TanqueCln abstract sealed {
	public:
		static bool EstaBloqueado(Mapa^ mapa, Tanque^ t, int nx, int ny);
		static bool Mover(Mapa^ mapa, Tanque^ t, Direccion dir);
		static bool Disparar(Mapa^ mapa, Tanque^ t, bool deJugador);
		static bool Golpear(Tanque^ t);                  // true si el impacto destruye al tanque
		static void ActualizarEfectos(Tanque^ t);
		static bool AvanzarExplosion(Tanque^ t);         // true cuando termina la animacion
	private:
		static bool Choca(Tanque^ otro, Tanque^ t, int nx, int ny);
		static void Alinear(Mapa^ mapa, Tanque^ t, bool horizontal);
	};
}
