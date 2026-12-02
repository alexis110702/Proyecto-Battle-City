#include "EstadoPartidaCln.h"
#include "FachadaJuego.h"

using namespace System;
using namespace CadBattle;
using namespace ClnBattle;

// ---------------------------------------------------------------- Menu
String^ EstadoMenu::TextoOpcion(FachadaJuego^ juego, int indice) {
	if (indice == 0) return L"JUGAR";
	if (indice == 1) return String::Format(L"DIFICULTAD:  < {0} >", FachadaJuego::NombreDificultad(juego->DificultadElegida));
	if (juego->SonidoActivo) return L"SONIDO:  SÍ";
	return L"SONIDO:  NO";
}

void EstadoMenu::Confirmar(FachadaJuego^ juego) {
	if (Seleccion == 0) juego->IniciarPartida();          // pasa a EstadoPreparando
	else if (Seleccion == 1) juego->CambiarDificultad(1);
	else juego->AlternarSonido();
}

void EstadoMenu::Cancelar(FachadaJuego^ juego) {
	// a proposito no hace nada: en la feria nadie debe cerrar el juego por accidente
	Seleccion = 0;
}

void EstadoMenu::Navegar(FachadaJuego^ juego, int dx, int dy) {
	EstadoPartida::Navegar(juego, dx, dy);                // arriba / abajo
	if (dx == 0) return;
	if (Seleccion == 1) juego->CambiarDificultad(dx);     // izquierda / derecha
	else if (Seleccion == 2) juego->AlternarSonido();
}

// ---------------------------------------------------------- Preparando
void EstadoPreparando::Actualizar(FachadaJuego^ juego, int direccion, bool dispara) {
	if (Ticks >= Config::TicksPreparacion) juego->CambiarEstado(gcnew EstadoJugando());
}

void EstadoPreparando::Confirmar(FachadaJuego^ juego) {
	juego->CambiarEstado(gcnew EstadoJugando());
}

void EstadoPreparando::Cancelar(FachadaJuego^ juego) {
	juego->IrAlMenu();
}

// ------------------------------------------------------------- Jugando
void EstadoJugando::Actualizar(FachadaJuego^ juego, int direccion, bool dispara) {
	juego->ActualizarMundo(direccion, dispara);

	EstadoJuego^ estado = juego->Partida;
	// se deja correr la animacion final (explosion) antes de cambiar de pantalla
	if (estado->Resultado == ResultadoJuego::EnCurso || estado->TicksFin < 45) return;

	if (estado->Resultado == ResultadoJuego::Derrota)
		juego->CambiarEstado(gcnew EstadoFinPartida(false));
	else if (estado->Nivel < Config::NivelesTotal)
		juego->CambiarEstado(gcnew EstadoNivelCompletado());
	else
		juego->CambiarEstado(gcnew EstadoFinPartida(true));
}

void EstadoJugando::Pausar(FachadaJuego^ juego) {
	juego->CambiarEstado(gcnew EstadoPausa());
}

void EstadoJugando::Cancelar(FachadaJuego^ juego) {
	juego->CambiarEstado(gcnew EstadoPausa());
}

// --------------------------------------------------------------- Pausa
String^ EstadoPausa::TextoOpcion(FachadaJuego^ juego, int indice) {
	if (indice == 0) return L"CONTINUAR";
	if (indice == 1) return L"REINICIAR PARTIDA";
	return L"MENÚ PRINCIPAL";
}

void EstadoPausa::Confirmar(FachadaJuego^ juego) {
	if (Seleccion == 0) juego->CambiarEstado(gcnew EstadoJugando());
	else if (Seleccion == 1) juego->IniciarPartida();
	else juego->IrAlMenu();
}

void EstadoPausa::Pausar(FachadaJuego^ juego) {
	juego->CambiarEstado(gcnew EstadoJugando());
}

void EstadoPausa::Cancelar(FachadaJuego^ juego) {
	juego->CambiarEstado(gcnew EstadoJugando());       // Esc cierra el menu de pausa
}

void EstadoPausa::Reiniciar(FachadaJuego^ juego) {
	juego->IniciarPartida();
}

// ---------------------------------------------------- Nivel completado
void EstadoNivelCompletado::Continuar(FachadaJuego^ juego) {
	if (juego->AvanzarNivel()) juego->CambiarEstado(gcnew EstadoPreparando());
	else juego->CambiarEstado(gcnew EstadoFinPartida(true));
}

void EstadoNivelCompletado::Actualizar(FachadaJuego^ juego, int direccion, bool dispara) {
	if (Ticks >= Config::TicksResumenNivel) Continuar(juego);
}

void EstadoNivelCompletado::Confirmar(FachadaJuego^ juego) {
	if (Ticks > 15) Continuar(juego);     // evita saltar el resumen por una tecla que quedo presionada
}

// ------------------------------------------------------- Fin de partida
String^ EstadoFinPartida::TextoOpcion(FachadaJuego^ juego, int indice) {
	if (indice == 0) return L"JUGAR DE NUEVO";
	return L"MENÚ PRINCIPAL";
}

void EstadoFinPartida::Entrar(FachadaJuego^ juego) {
	juego->PrepararFin();
}

void EstadoFinPartida::Confirmar(FachadaJuego^ juego) {
	if (Ticks <= 15) return;
	if (juego->PidiendoIniciales) {
		juego->GuardarPuntuacion();      // registra las iniciales
		return;
	}
	if (Seleccion == 0) juego->IniciarPartida();
	else juego->IrAlMenu();
}

void EstadoFinPartida::Cancelar(FachadaJuego^ juego) {
	juego->GuardarPuntuacion();      // si no escribio iniciales se guarda como "---"
	juego->IrAlMenu();
}
