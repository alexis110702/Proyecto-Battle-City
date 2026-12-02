#pragma once
#include "ObservadorCln.h"
#include "EstadoPartidaCln.h"

using namespace CadBattle;

namespace ClnBattle {
	using namespace System;
	using namespace System::Collections::Generic;

	// =====================================================================
	//  PATRON FACADE (estructural)
	//  Unico punto de entrada de la capa de presentacion a la capa de negocio.
	//  Oculta los subsistemas JuegoCln, MapaCln, EnemigoCln, ProyectilCln,
	//  PowerUpCln, PuntuacionCad, el notificador de eventos y la maquina de estados.
	//  El formulario solo envia teclas (comandos) y consulta datos para dibujar.
	//  Ademas es el CONTEXTO del patron State.
	// =====================================================================
	public ref class FachadaJuego {
	public:
		FachadaJuego();

		// ---------------- consultas para dibujar ----------------
		property Mapa^ MapaActual { Mapa^ get() { return mapa; } }
		property EstadoJuego^ Partida { EstadoJuego^ get() { return estado; } }
		property FasePartida Fase { FasePartida get() { return estadoActual->Fase; } }
		property int TicksFase { int get() { return estadoActual->Ticks; } }
		property int Mejor { int get(); }
		property int EnemigosRestantes { int get(); }
		property int NivelesTotal { int get() { return Config::NivelesTotal; } }
		property List<Puntuacion^>^ Ranking { List<Puntuacion^>^ get() { return ranking; } }
		property EstadisticasCln^ Estadisticas { EstadisticasCln^ get() { return estadisticas; } }
		property NotificadorJuego^ Eventos { NotificadorJuego^ get() { return eventos; } }
		property String^ Iniciales { String^ get() { return iniciales; } }
		property bool PidiendoIniciales { bool get() { return pidiendoIniciales; } }
		property bool EsRecord { bool get() { return esRecord; } }
		property NivelDificultad DificultadElegida { NivelDificultad get() { return preferencias->Dificultad; } }
		property bool SonidoActivo { bool get() { return preferencias->SonidoActivo; } }
		// menu del estado actual (cada estado define sus opciones)
		property int Seleccion { int get() { return estadoActual->Seleccion; } }
		property int CantidadOpciones { int get() { return estadoActual->CantidadOpciones; } }
		String^ TextoOpcion(int indice) { return estadoActual->TextoOpcion(this, indice); }
		static String^ NombreDificultad(NivelDificultad d);

		// ---------------- comandos (entrada del usuario) ----------------
		void Tick(int direccion, bool dispara);      // se llama cada 30 ms
		void Confirmar();                            // Enter
		void Pausar();                               // P
		void Cancelar();                             // Esc
		void Reiniciar();                            // R
		void EscribirLetra(wchar_t letra);           // iniciales del ranking
		void BorrarLetra();
		void Navegar(int dx, int dy);                // flechas dentro de los menus
		void AlternarSonido();                       // tecla M

	internal:
		// ---------------- operaciones que usan los estados ----------------
		void CambiarEstado(EstadoPartida^ nuevo);
		void IrAlMenu();
		void IniciarPartida();
		void CargarNivel();
		bool AvanzarNivel();                         // false si ya no hay mas niveles
		void ActualizarMundo(int direccion, bool dispara);
		void PrepararFin();
		void GuardarPuntuacion();
		void CambiarDificultad(int delta);

	private:
		Mapa^ mapa;
		EstadoJuego^ estado;
		EstadoPartida^ estadoActual;
		NotificadorJuego^ eventos;
		EstadisticasCln^ estadisticas;
		List<Puntuacion^>^ ranking;
		Preferencias^ preferencias;
		int mejor;
		String^ iniciales;
		bool pidiendoIniciales;
		bool esRecord;
		bool puntuacionGuardada;
	};
}
