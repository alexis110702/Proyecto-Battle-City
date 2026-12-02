#include "JuegoCln.h"
#include "MapaCln.h"
#include "JugadorCln.h"
#include "EnemigoCln.h"
#include "ProyectilCln.h"
#include "PowerUpCln.h"

using namespace CadBattle;
using namespace ClnBattle;

EstadoJuego^ JuegoCln::NuevaPartida(NivelDificultad dificultad) {
	EstadoJuego^ estado = gcnew EstadoJuego(1);
	estado->Dificultad = dificultad;
	return estado;
}

int JuegoCln::VidasIniciales(NivelDificultad dificultad) {
	if (dificultad == NivelDificultad::Facil) return 5;
	if (dificultad == NivelDificultad::Dificil) return 2;
	return Config::VidasIniciales;
}

Preferencias^ JuegoCln::LeerPreferencias() {
	return ConfiguracionCad::Leer();
}

void JuegoCln::GuardarPreferencias(Preferencias^ p) {
	ConfiguracionCad::Guardar(p);
}

Mapa^ JuegoCln::CargarNivel(EstadoJuego^ estado, int vidas) {
	estado->Resultado = ResultadoJuego::EnCurso;
	estado->TicksFin = 0;
	estado->Destruidos = 0;
	estado->PuntosInicioNivel = estado->Puntuacion;
	estado->Combo = 0;
	estado->TicksCombo = 0;
	estado->MejorCombo = 0;
	return MapaCln::Cargar(estado->Nivel, vidas, estado->Dificultad);
}

bool JuegoCln::HaySiguienteNivel(EstadoJuego^ estado) {
	return estado->Nivel < Config::NivelesTotal;
}

void JuegoCln::AvanzarNivel(EstadoJuego^ estado) {
	estado->Nivel++;
}

int JuegoCln::EnemigosRestantes(Mapa^ mapa) {
	int n = mapa->EnemigosPendientes;
	for each (Enemigo^ e in mapa->Enemigos) {
		if (e->Estado == EstadoTanque::Vivo) n++;
	}
	return n;
}

void JuegoCln::GuardarPuntuacion(EstadoJuego^ estado, System::String^ nombre) {
	PuntuacionCad::Guardar(nombre, estado->Nivel, estado->Puntuacion);
}

int JuegoCln::MejorPuntuacion() {
	return PuntuacionCad::Mejor();
}

System::Collections::Generic::List<Puntuacion^>^ JuegoCln::Ranking(int cantidad) {
	return PuntuacionCad::Mejores(cantidad);
}

bool JuegoCln::EntraEnRanking(int puntos) {
	if (puntos <= 0) return false;
	System::Collections::Generic::List<Puntuacion^>^ top = PuntuacionCad::Mejores(Config::TamRanking);
	if (top->Count < Config::TamRanking) return true;
	return puntos > top[top->Count - 1]->Puntos;
}

void JuegoCln::VerificarFin(Mapa^ mapa, EstadoJuego^ estado) {
	// derrota: la base fue destruida o el jugador se quedo sin vidas
	if (!mapa->Base->Activo || mapa->TanqueJugador->Estado == EstadoTanque::Destruido) {
		estado->Resultado = ResultadoJuego::Derrota;
	}
	// victoria: no quedan enemigos por aparecer ni en el mapa y la base sigue intacta
	else if (mapa->EnemigosPendientes == 0 && mapa->Enemigos->Count == 0) {
		estado->Resultado = ResultadoJuego::Victoria;
	}
}

void JuegoCln::Actualizar(Mapa^ mapa, EstadoJuego^ estado, int dirJugador, bool dispara, NotificadorJuego^ eventos) {
	if (estado->Resultado != ResultadoJuego::EnCurso) {
		// la partida ya termino: solo avanza la animacion final
		if (!mapa->Base->Activo) mapa->Base->Duracion++;
		estado->TicksFin++;
		return;
	}

	// el combo se pierde si pasa demasiado tiempo sin destruir enemigos
	if (estado->TicksCombo > 0) {
		estado->TicksCombo--;
		if (estado->TicksCombo == 0) estado->Combo = 0;
	}

	JugadorCln::Controlar(mapa, dirJugador, dispara, eventos);
	JugadorCln::Actualizar(mapa, estado, eventos);
	EnemigoCln::Generar(mapa, estado, eventos);
	EnemigoCln::Actualizar(mapa, estado, eventos);
	ProyectilCln::Actualizar(mapa, estado, eventos);
	PowerUpCln::Actualizar(mapa, estado, eventos);
	MapaCln::Limpiar(mapa);
	VerificarFin(mapa, estado);
}
