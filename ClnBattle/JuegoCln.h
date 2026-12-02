#pragma once
#include "ObservadorCln.h"

using namespace CadBattle;

namespace ClnBattle {
	/// Subsistema del ciclo principal: inicializacion, actualizacion y condiciones de victoria o derrota.
	/// La capa de presentacion NO lo usa directamente: accede a traves de FachadaJuego (patron Facade).
	public ref class JuegoCln abstract sealed {
	public:
		static EstadoJuego^ NuevaPartida(NivelDificultad dificultad);
		static int VidasIniciales(NivelDificultad dificultad);
		static Preferencias^ LeerPreferencias();
		static void GuardarPreferencias(Preferencias^ p);
		static Mapa^ CargarNivel(EstadoJuego^ estado, int vidas);
		static void Actualizar(Mapa^ mapa, EstadoJuego^ estado, int dirJugador, bool dispara, NotificadorJuego^ eventos);
		static bool HaySiguienteNivel(EstadoJuego^ estado);
		static void AvanzarNivel(EstadoJuego^ estado);
		static int EnemigosRestantes(Mapa^ mapa);
		static void GuardarPuntuacion(EstadoJuego^ estado, System::String^ nombre);
		static int MejorPuntuacion();
		static System::Collections::Generic::List<Puntuacion^>^ Ranking(int cantidad);
		static bool EntraEnRanking(int puntos);
	private:
		static void VerificarFin(Mapa^ mapa, EstadoJuego^ estado);
	};
}
