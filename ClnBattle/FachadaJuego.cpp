#include "FachadaJuego.h"
#include "JuegoCln.h"

using namespace System;
using namespace CadBattle;
using namespace ClnBattle;

FachadaJuego::FachadaJuego() {
	eventos = gcnew NotificadorJuego();
	estadisticas = gcnew EstadisticasCln();
	eventos->Suscribir(estadisticas);     // primer observador (capa de negocio)
	preferencias = JuegoCln::LeerPreferencias();
	iniciales = L"";
	pidiendoIniciales = false;
	esRecord = false;
	puntuacionGuardada = true;
	IrAlMenu();
}

// =====================================================================
//  Consultas
// =====================================================================
int FachadaJuego::Mejor::get() {
	return Math::Max(mejor, estado != nullptr ? estado->Puntuacion : 0);
}

int FachadaJuego::EnemigosRestantes::get() {
	return mapa != nullptr ? JuegoCln::EnemigosRestantes(mapa) : 0;
}

// =====================================================================
//  Comandos: todos se delegan en el estado actual (patron State)
// =====================================================================
void FachadaJuego::Tick(int direccion, bool dispara) {
	estadoActual->Ticks++;
	estadoActual->Actualizar(this, direccion, dispara);
}

void FachadaJuego::Confirmar() { estadoActual->Confirmar(this); }
void FachadaJuego::Pausar() { estadoActual->Pausar(this); }
void FachadaJuego::Cancelar() { estadoActual->Cancelar(this); }
void FachadaJuego::Reiniciar() { estadoActual->Reiniciar(this); }

void FachadaJuego::EscribirLetra(wchar_t letra) {
	if (!pidiendoIniciales || iniciales->Length >= 3) return;
	letra = Char::ToUpper(letra);
	if ((letra >= L'A' && letra <= L'Z') || (letra >= L'0' && letra <= L'9'))
		iniciales = String::Concat(iniciales, Char::ToString(letra));
}

String^ FachadaJuego::NombreDificultad(NivelDificultad d) {
	if (d == NivelDificultad::Facil) return L"FÁCIL";
	if (d == NivelDificultad::Dificil) return L"DIFÍCIL";
	return L"NORMAL";
}

void FachadaJuego::Navegar(int dx, int dy) {
	estadoActual->Navegar(this, dx, dy);
}

void FachadaJuego::AlternarSonido() {
	preferencias->SonidoActivo = !preferencias->SonidoActivo;
	JuegoCln::GuardarPreferencias(preferencias);
}

void FachadaJuego::CambiarDificultad(int delta) {
	int d = (static_cast<int>(preferencias->Dificultad) + delta + 3) % 3;
	preferencias->Dificultad = static_cast<NivelDificultad>(d);
	JuegoCln::GuardarPreferencias(preferencias);
}

void FachadaJuego::BorrarLetra() {
	if (pidiendoIniciales && iniciales->Length > 0)
		iniciales = iniciales->Substring(0, iniciales->Length - 1);
}

// =====================================================================
//  Operaciones internas (las usan los estados)
// =====================================================================
void FachadaJuego::CambiarEstado(EstadoPartida^ nuevo) {
	estadoActual = nuevo;
	estadoActual->Ticks = 0;
	estadoActual->Entrar(this);
}

void FachadaJuego::IrAlMenu() {
	ranking = JuegoCln::Ranking(Config::TamRanking);
	mejor = JuegoCln::MejorPuntuacion();
	// se carga el nivel 1 solo como fondo decorativo del menu
	estado = JuegoCln::NuevaPartida(preferencias->Dificultad);
	mapa = JuegoCln::CargarNivel(estado, JuegoCln::VidasIniciales(preferencias->Dificultad));
	pidiendoIniciales = false;
	CambiarEstado(gcnew EstadoMenu());
}

void FachadaJuego::IniciarPartida() {
	estado = JuegoCln::NuevaPartida(preferencias->Dificultad);
	mapa = nullptr;
	pidiendoIniciales = false;
	esRecord = false;
	puntuacionGuardada = false;
	iniciales = L"";
	mejor = JuegoCln::MejorPuntuacion();
	CargarNivel();
	CambiarEstado(gcnew EstadoPreparando());
}

void FachadaJuego::CargarNivel() {
	int vidas = (mapa != nullptr) ? mapa->TanqueJugador->Vidas : JuegoCln::VidasIniciales(estado->Dificultad);
	mapa = JuegoCln::CargarNivel(estado, vidas);
	estadisticas->Reiniciar();
}

bool FachadaJuego::AvanzarNivel() {
	if (!JuegoCln::HaySiguienteNivel(estado)) return false;
	JuegoCln::AvanzarNivel(estado);
	CargarNivel();
	return true;
}

void FachadaJuego::ActualizarMundo(int direccion, bool dispara) {
	JuegoCln::Actualizar(mapa, estado, direccion, dispara, eventos);
}

void FachadaJuego::PrepararFin() {
	esRecord = estado->Puntuacion > mejor && estado->Puntuacion > 0;
	pidiendoIniciales = !puntuacionGuardada && JuegoCln::EntraEnRanking(estado->Puntuacion);
	if (!pidiendoIniciales) GuardarPuntuacion();
}

void FachadaJuego::GuardarPuntuacion() {
	if (puntuacionGuardada) return;
	String^ nombre = L"---";
	if (iniciales->Length > 0) nombre = iniciales;
	JuegoCln::GuardarPuntuacion(estado, nombre);
	puntuacionGuardada = true;
	pidiendoIniciales = false;
	ranking = JuegoCln::Ranking(Config::TamRanking);
}
