#pragma once
#include "LoreViewer.h"
#include "LoreEvent.h"
#include "loreManager.h"
#include "Tablero.h"
#include "Militar.h"
#include "audioManager.h"
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

namespace warstrategy {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::IO;
	using namespace System::Diagnostics;

	/// <summary>
	/// Resumen de formMain
	/// </summary>
	public ref class formMain : public System::Windows::Forms::Form
	{
	public:
		formMain(void)
		{
			InicializarBatalla(1);

		}

		// 1 = Stalingrado, 2 = Normandia, 3 = Berlin
		formMain(int escenarioSeleccionado)
		{
			InicializarBatalla(escenarioSeleccionado);
			EstilizarBoton(btnVolver);
			EstilizarBoton(btnVerTerrenos);
			EstilizarBoton(btnTerminarTurno);
;
		}

	private:
		LoreViewer^ visorLore;
		Tablero* tablero;
		int filaSeleccionada = -1;
		int columnaSeleccionada = -1;
		bool mostrarGrid = false;
		bool mostrarTerrenos = false;
		Militar* militar;

		bool nivelFinalizado = false;
		String^ jugador = L"Jugador 1";
		int nroNivel = 1;
		int puntaje = 0;
		double segundosFinales = 0.0;
		DateTime horaInicio;
		DateTime horaFin;

		int idEscenario;
		vector<Militar*>* unidadesEquipo0;
		vector<Militar*>* unidadesEquipo1;
		Militar* unidadSeleccionada;
		int turnoActual;

		int enemigosIniciales;
		bool eventoMitadDisparado;
		bool esperandoCierreLoreFinal;

	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::Button^ btnTerminarTurno;
	private: System::Windows::Forms::Button^ btnVerTerrenos;
	private: System::Windows::Forms::Button^ btnVolver;
	private: System::Windows::Forms::Label^ lblTurno;
	private: System::Windows::Forms::Label^ lblInfoUnidad;
	private: System::Windows::Forms::PictureBox^ pictureBox2;


		   warstrategy::LoreManager* manager;



		   void GuardarPuntaje()
		   {
			   try
			   {
				   String^ ruta = L"scores.bin";

				   BinaryWriter^ archivo = gcnew BinaryWriter(
					   File::Open(ruta, FileMode::Append)
				   );

				   archivo->Write(jugador);
				   archivo->Write(nroNivel);
				   archivo->Write(puntaje);

				   archivo->Close();
			   }
			   catch (Exception^ e)
			   {
				   MessageBox::Show(L"Error al guardar puntaje: " + e->Message);
			   }
		   }

		   void InicializarBatalla(int escenario)
		   {
			   InitializeComponent();
			   this->KeyPreview = true;

			   idEscenario = escenario;
			   if (idEscenario == 1)
			   {
				   AudioManager::ReproducirMusica(L"Assets/Audio/stalingrado.mp3");
			   }
			   else if (idEscenario == 2)
			   {
				   AudioManager::ReproducirMusica(L"Assets/Audio/normandia.mp3");
			   }
			   if (idEscenario < 1 || idEscenario > 3)
			   {
				   idEscenario = 1;
			   }

			   manager = new warstrategy::LoreManager();
			   visorLore = gcnew LoreViewer();

			   unidadesEquipo0 = new vector<Militar*>();
			   unidadesEquipo1 = new vector<Militar*>();
			   unidadSeleccionada = nullptr;
			   turnoActual = 0;
			   nroNivel = idEscenario;

			   nivelFinalizado = false;
			   eventoMitadDisparado = false;
			   esperandoCierreLoreFinal = false;

			   ConfigurarVisorLore();
			   ConfigurarEscenarioVisualYTerrenos();
			   InicializarUnidadesEscenario();

			   enemigosIniciales = ContarUnidadesVivas(unidadesEquipo1);
			   horaInicio = DateTime::Now;

			   ActualizarEtiquetasEstado(L"Selecciona una unidad de tu equipo para mover o atacar.");
			   manager->DispararInicioEscenario(idEscenario, visorLore);
		   }
		 
		   void EstilizarBoton(Button^ boton)
		   {
			   boton->FlatStyle = FlatStyle::Flat;

			   boton->FlatAppearance->BorderSize = 1;
			   boton->FlatAppearance->BorderColor =
				   Color::FromArgb(180, 150, 90);

			   boton->FlatAppearance->MouseOverBackColor =
				   Color::FromArgb(75, 85, 65);

			   boton->FlatAppearance->MouseDownBackColor =
				   Color::FromArgb(100, 85, 55);

			   boton->BackColor = Color::FromArgb(35, 43, 36);
			   boton->ForeColor = Color::FromArgb(230, 215, 175);

			   boton->Font = gcnew Drawing::Font(
				   L"Segoe UI Semibold",
				   13,
				   FontStyle::Bold
			   );

			   boton->Cursor = Cursors::Hand;
			   boton->UseVisualStyleBackColor = false;
		   }
		   void ConfigurarEscenarioVisualYTerrenos()
		   {
			   tablero = new Tablero(16, 32, 0, 0);

			   String^ rutaMapa = L"Assets/mapas/stalingrado.png";
			   String^ tituloEscenario = L"War Strategy - Batalla de Stalingrado";

			   if (idEscenario == 2)
			   {
				   delete tablero;
				   tablero = new Tablero(16, 34, 0, 0);

				   rutaMapa = L"Assets/mapas/Normandia.png";
				   tituloEscenario = L"War Strategy - Desembarco de Normandia";
			   }
			   else if (idEscenario == 3)
			   {
				   delete tablero;
				   tablero = new Tablero(16, 32, 0, 0);

				   rutaMapa = L"Assets/mapas/berlin.png";
				   tituloEscenario = L"War Strategy - Batalla de Berlin";
			   }

			   this->Text = tituloEscenario;

			   if (System::IO::File::Exists(rutaMapa))
			   {
				   pictureBox1->Image = Image::FromFile(rutaMapa);
			   }

			   // costes de PM (0.5, 1.0, 1.0/2.0, 2.0, 4.0, 100.0)
			   tablero->CargarTerrenosEscenario(idEscenario);
		   }

		   // Leer parametros desde PARAMETERS.txt
		   void InicializarUnidadesEscenario()
		   {
			   StreamReader^ archivo = nullptr;

			   try
			   {
				   archivo = gcnew StreamReader(L"PARAMETERS.txt");

				   bool escenarioEncontrado = false;
				   bool leyendoUnidades = false;

				   while (!archivo->EndOfStream)
				   {
					   String^ linea = archivo->ReadLine();

					   if (String::IsNullOrWhiteSpace(linea))
						   continue;

					   linea = linea->Trim();

					   if (linea == L"[ESCENARIO_" + idEscenario + L"]")
					   {
						   escenarioEncontrado = true;
						   continue;
					   }

					   if (!escenarioEncontrado)
						   continue;

					   if (linea->StartsWith(L"[ESCENARIO_"))
						   break;

					   if (linea == L"[UNIDADES]")
					   {
						   leyendoUnidades = true;
						   continue;
					   }

					   if (!leyendoUnidades)
						   continue;

					   int pos1 = linea->IndexOf(L',');
					   int pos2 = linea->IndexOf(L',', pos1 + 1);
					   int pos3 = linea->IndexOf(L',', pos2 + 1);

					   if (pos1 == -1 || pos2 == -1 || pos3 == -1)
						   throw gcnew Exception(L"Formato incorrecto: " + linea);

					   int equipo = Int32::Parse(
						   linea->Substring(0, pos1)->Trim()
					   );

					   int fila = Int32::Parse(
						   linea->Substring(pos1 + 1, pos2 - pos1 - 1)->Trim()
					   );

					   int columna = Int32::Parse(
						   linea->Substring(pos2 + 1, pos3 - pos2 - 1)->Trim()
					   );

					   String^ tipo = linea->Substring(pos3 + 1)->Trim();

					   TipoUnidad tipoUnidad;

					   if (tipo == L"INFANTERIA")
						   tipoUnidad = INFANTERIA;
					   else if (tipo == L"TANQUE")
						   tipoUnidad = TANQUE;
					   else if (tipo == L"CAZACARROS")
						   tipoUnidad = CAZACARROS;
					   else if (tipo == L"BAZOOKA")
						   tipoUnidad = BAZOOKA;
					   else
						   throw gcnew Exception(L"Tipo de unidad desconocido: " + tipo);

					   Militar* nuevaUnidad = new Militar(
						   equipo, fila, columna, tipoUnidad
					   );

					   AgregarUnidadAEquipo(nuevaUnidad, fila, columna);
				   }

				   if (!escenarioEncontrado)
					   throw gcnew Exception(L"No se encontro el escenario.");

				   if (!leyendoUnidades)
					   throw gcnew Exception(L"No se encontro la seccion UNIDADES.");

				   tablero->IniciarTurnoEquipo(*unidadesEquipo0);
			   }
			   catch (Exception^ e)
			   {
				   MessageBox::Show(L"Error al cargar las unidades: " + e->Message);
			   }
			   finally
			   {
				   if (archivo != nullptr)
					   archivo->Close();
			   }
		   }

		   void AgregarUnidadAEquipo(Militar* unidad, int fila, int columna)
		   {
			   if (unidad == nullptr || tablero == nullptr)
				   return;

			   if (tablero->ColocarUnidad(unidad, fila, columna))
			   {
				   if (unidad->ObtenerEquipo() == 0)
				   {
					   unidadesEquipo0->push_back(unidad);
				   }
				   else
				   {
					   unidadesEquipo1->push_back(unidad);
				   }
			   }
		   }

		   int ContarUnidadesVivas(vector<Militar*>* lista)
		   {
			   if (lista == nullptr)
				   return 0;

			   int vivas = 0;
			   for (size_t i = 0; i < lista->size(); i++)
			   {
				   Militar* u = (*lista)[i];
				   if (u != nullptr && u->EstaVivo())
				   {
					   vivas++;
				   }
			   }
			   return vivas;
		   }

		   String^ ObtenerTextoTerreno(TipoTerreno terreno)
		   {
			   if (terreno == CALLE)
			   {
				   return L"Calle / Puente (0.5 PM, Def 0%)";
			   }
			   if (terreno == CESPED)
			   {
				   return L"Cesped (1.0 PM, Def 0%)";
			   }
			   if (terreno == AGUA)
			   {
				   return L"Agua Orilla (1-2 PM, Def -15%)";
			   }
			   if (terreno == AGUA_PROFUNDA)
			   {
				   return L"Agua Profunda (100 PM - Usar Puente)";
			   }
			   if (terreno == ARENA)
			   {
				   return L"Arena (2.0 PM, Def -10%)";
			   }
			   return L"Edificio (4.0 PM, Def +25%)";
		   }

		   void ActualizarEtiquetasEstado(String^ mensajeExtra)
		   {
			   if (turnoActual == 0)
			   {
				   lblTurno->Text = L"TURNO: EQUIPO 1 (Azul)";
				   lblTurno->ForeColor = Color::DarkBlue;
			   }
			   else
			   {
				   lblTurno->Text = L"TURNO: EQUIPO 2 (Rojo)";
				   lblTurno->ForeColor = Color::DarkRed;
			   }

			   if (unidadSeleccionada != nullptr && unidadSeleccionada->EstaVivo())
			   {
				   String^ nombreUnidad = gcnew String(unidadSeleccionada->ObtenerNombre().c_str());
				   int pv = unidadSeleccionada->ObtenerVida();
				   int pvMax = unidadSeleccionada->ObtenerVidaMax();
				   double pm = unidadSeleccionada->ObtenerMovimientoRestante();
				   int atrinch = unidadSeleccionada->ObtenerTurnosAtrincherado();

				   String^ estadoAtaque = L"Listo";
				   if (unidadSeleccionada->YaAtacoEsteTurno())
				   {
					   estadoAtaque = L"Ya ataco";
				   }

				   lblInfoUnidad->Text = String::Format(
					   L"{0} | PV: {1}/{2} | PM: {3:0.0} | Atrinch: +{4}% | {5} -- {6}",
					   nombreUnidad,
					   pv,
					   pvMax,
					   pm,
					   atrinch * 5,
					   estadoAtaque,
					   mensajeExtra
				   );
			   }
			   else
			   {
				   lblInfoUnidad->Text = mensajeExtra;
			   }
		   }

		   void VerificarVictoria()
		   {
			   int vivas0 = ContarUnidadesVivas(unidadesEquipo0);
			   int vivas1 = ContarUnidadesVivas(unidadesEquipo1);

			   // Evento de mitad de batalla (Stalingrado: mitad de tropas alemanas destruidas)
			   int enemigosDestruidos = enemigosIniciales - vivas1;
			   if (!eventoMitadDisparado && vivas1 > 0 && enemigosIniciales > 0 && enemigosDestruidos * 2 >= enemigosIniciales)
			   {
				   eventoMitadDisparado = true;
				   if (manager != nullptr)
				   {
					   manager->DispararMitadBatalla(idEscenario, visorLore);
				   }
			   }

			   if (nivelFinalizado)
				   return;

			   if (vivas0 == 0 || vivas1 == 0)
			   {
				   nivelFinalizado = true;

				   horaFin = DateTime::Now;
				   TimeSpan tiempoTranscurrido = horaFin - horaInicio;
				   segundosFinales = tiempoTranscurrido.TotalSeconds;

				   puntaje = Math::Max(0, 10000 - (int)(segundosFinales * 10));
				   GuardarPuntaje();

				   if (vivas0 == 0)
				   {
					   MessageBox::Show(
						   String::Format(
							   L"Derrota del Equipo 1.\n\nJugador: {0}\nNivel: {1}\nTiempo: {2:F2} segundos\nPuntaje: {3}",
							   jugador, nroNivel, segundosFinales, puntaje
						   ),
						   L"Fin de la Batalla",
						   MessageBoxButtons::OK,
						   MessageBoxIcon::Information
					   );
					   this->Close();
				   }
				   else
				   {
					   if (manager != nullptr)
					   {
						   manager->DispararFinalEscenario(idEscenario, visorLore);
					   }

					   if (visorLore != nullptr && visorLore->Visible)
					   {
						   esperandoCierreLoreFinal = true;
						   ActualizarEtiquetasEstado(L"Victoria! Lee el desenlace historico.");
					   }
					   else
					   {
						   MessageBox::Show(
							   String::Format(
								   L"¡Victoria del Equipo 1!\n\nJugador: {0}\nNivel: {1}\nTiempo: {2:F2} segundos\nPuntaje: {3}",
								   jugador, nroNivel, segundosFinales, puntaje
							   ),
							   L"Fin de la Batalla",
							   MessageBoxButtons::OK,
							   MessageBoxIcon::Information
						   );
						   this->Close();
					   }
				   }
			   }
		   }

		   
		   void GanarNivelAutomatico()
		   {
			   if (nivelFinalizado || tablero == nullptr)
				   return;

			   if (unidadesEquipo1 != nullptr)
			   {
				   for (size_t i = 0; i < unidadesEquipo1->size(); i++)
				   {
					   Militar* enemigo = (*unidadesEquipo1)[i];
					   if (enemigo != nullptr && enemigo->EstaVivo())
					   {
						   enemigo->RecibirDanio(enemigo->ObtenerVida());
					   }
				   }
			   }

			   unidadSeleccionada = nullptr;
			   tablero->LimpiarEstadosCasillas();
			   filaSeleccionada = -1;
			   columnaSeleccionada = -1;

			   ActualizarEtiquetasEstado(L"Nivel ganado.");
			   VerificarVictoria();
			   pictureBox1->Invalidate();
		   }

		   void DibujarUnidadConEstado(Graphics^ g, Militar* u, float desplazamientoX, float desplazamientoY, float anchoVisual, float altoVisual)
		   {
			   if (u == nullptr || !u->EstaVivo())
				   return;

			   float x = desplazamientoX + u->ObtenerColumna() * anchoVisual;
			   float y = desplazamientoY + u->ObtenerFila() * altoVisual;

			   String^ ruta = gcnew String(u->ObtenerSprite().c_str());

			   if (System::IO::File::Exists(ruta))
			   {
				   Image^ imagenUnidad = Image::FromFile(ruta);

				   if (u->ObtenerEquipo() == 1)
				   {
					   imagenUnidad->RotateFlip(RotateFlipType::RotateNoneFlipX);
				   }

				   g->DrawImage(
					   imagenUnidad,
					   x,
					   y,
					   anchoVisual,
					   altoVisual
				   );
				   delete imagenUnidad;
			   }
			   else
			   {
				   Color colorFicha = Color::SteelBlue;
				   if (u->ObtenerEquipo() == 1)
				   {
					   colorFicha = Color::IndianRed;
				   }
				   SolidBrush^ brochaFicha = gcnew SolidBrush(colorFicha);
				   g->FillEllipse(brochaFicha, x + 4.0f, y + 4.0f, anchoVisual - 8.0f, altoVisual - 8.0f);
				   delete brochaFicha;
			   }

			   // Borde de identificacion de equipo
			   Color colorBorde = Color::DodgerBlue;
			   if (u->ObtenerEquipo() == 1)
			   {
				   colorBorde = Color::Crimson;
			   }
			   Pen^ penEquipo = gcnew Pen(colorBorde, 2.0f);
			   g->DrawRectangle(penEquipo, x + 1.0f, y + 1.0f, anchoVisual - 2.0f, altoVisual - 2.0f);
			   delete penEquipo;

			   // Barra de vida (PV) en la parte inferior de la casilla
			   float margen = 3.0f;
			   float altoBarra = 5.0f;
			   float anchoTotalBarra = anchoVisual - (margen * 2.0f);
			   if (anchoTotalBarra > 4.0f)
			   {
				   float ratioVida = (float)u->ObtenerVida() / (float)u->ObtenerVidaMax();
				   if (ratioVida < 0.0f) ratioVida = 0.0f;
				   if (ratioVida > 1.0f) ratioVida = 1.0f;

				   SolidBrush^ fondoBarra = gcnew SolidBrush(Color::Black);
				   g->FillRectangle(fondoBarra, x + margen, y + altoVisual - altoBarra - 2.0f, anchoTotalBarra, altoBarra);
				   delete fondoBarra;

				   Color colorVida = Color::LimeGreen;
				   if (ratioVida <= 0.25f)
				   {
					   colorVida = Color::Red;
				   }
				   else if (ratioVida <= 0.50f)
				   {
					   colorVida = Color::Gold;
				   }

				   SolidBrush^ rellenoBarra = gcnew SolidBrush(colorVida);
				   g->FillRectangle(rellenoBarra, x + margen, y + altoVisual - altoBarra - 2.0f, anchoTotalBarra * ratioVida, altoBarra);
				   delete rellenoBarra;
			   }

			   // Indicador visual de atrincheramiento (1 a 3 niveles en esquina superior derecha)
			   int nivelesAtrinch = u->ObtenerTurnosAtrincherado();
			   if (nivelesAtrinch > 0)
			   {
				   SolidBrush^ brochaEscudo = gcnew SolidBrush(Color::FromArgb(220, 40, 40, 40));
				   g->FillRectangle(brochaEscudo, x + anchoVisual - 16.0f, y + 2.0f, 14.0f, 12.0f);
				   delete brochaEscudo;

				   System::Drawing::Font^ fuenteBadge = gcnew System::Drawing::Font(L"Arial", 7.0f, FontStyle::Bold);
				   SolidBrush^ brochaTexto = gcnew SolidBrush(Color::Gold);
				   g->DrawString(
					   String::Format(L"A{0}", nivelesAtrinch),
					   fuenteBadge,
					   brochaTexto,
					   x + anchoVisual - 16.0f,
					   y + 2.0f
				   );
				   delete brochaTexto;
				   delete fuenteBadge;
			   }
		   }

		   // Configuracion del cuadro de Lore en la parte inferior
		   void ConfigurarVisorLore()
		   {
			   visorLore->AjustarTamano(this->ClientSize.Width);

			   visorLore->Location = System::Drawing::Point(
				   0,
				   this->ClientSize.Height - visorLore->Height
			   );

			   visorLore->Anchor =
				   AnchorStyles::Bottom |
				   AnchorStyles::Left |
				   AnchorStyles::Right;

			   visorLore->VisibleChanged += gcnew System::EventHandler(this, &formMain::visorLore_VisibleChanged);
			   this->Controls->Add(visorLore);
			   visorLore->BringToFront();
		   }

		   System::Void visorLore_VisibleChanged(System::Object^ sender, System::EventArgs^ e)
		   {
			   if (visorLore != nullptr && !visorLore->Visible && esperandoCierreLoreFinal)
			   {
				   esperandoCierreLoreFinal = false;
				   MessageBox::Show(
					   String::Format(
						   L"¡Victoria del Equipo 1!\n\nJugador: {0}\nNivel: {1}\nTiempo: {2:F2} segundos\nPuntaje: {3}",
						   jugador, nroNivel, segundosFinales, puntaje
					   ),
					   L"Fin de la Batalla",
					   MessageBoxButtons::OK,
					   MessageBoxIcon::Information
				   );
				   this->Close();
			   }
		   }

	protected:
		/// <summary>
		/// Limpiar los recursos que se estén usando.
		/// </summary>
		~formMain()
		{
			AudioManager::DetenerMusica();
			if (unidadesEquipo0 != nullptr)
			{
				for (size_t i = 0; i < unidadesEquipo0->size(); i++)
				{
					delete (*unidadesEquipo0)[i];
				}
				delete unidadesEquipo0;
				unidadesEquipo0 = nullptr;
			}

			if (unidadesEquipo1 != nullptr)
			{
				for (size_t i = 0; i < unidadesEquipo1->size(); i++)
				{
					delete (*unidadesEquipo1)[i];
				}
				delete unidadesEquipo1;
				unidadesEquipo1 = nullptr;
			}

			if (tablero != nullptr)
			{
				delete tablero;
				tablero = nullptr;
			}

			if (manager != nullptr)
			{
				delete manager;
				manager = nullptr;
			}

			if (components)
			{
				delete components;
			}
		}

	private:
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(formMain::typeid));
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->btnTerminarTurno = (gcnew System::Windows::Forms::Button());
			this->btnVerTerrenos = (gcnew System::Windows::Forms::Button());
			this->btnVolver = (gcnew System::Windows::Forms::Button());
			this->lblTurno = (gcnew System::Windows::Forms::Label());
			this->lblInfoUnidad = (gcnew System::Windows::Forms::Label());
			this->pictureBox2 = (gcnew System::Windows::Forms::PictureBox());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox2))->BeginInit();
			this->SuspendLayout();
			// 
			// pictureBox1
			// 
			this->pictureBox1->BackgroundImageLayout = System::Windows::Forms::ImageLayout::None;
			this->pictureBox1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.Image")));
			this->pictureBox1->Location = System::Drawing::Point(56, 105);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(953, 479);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pictureBox1->TabIndex = 0;
			this->pictureBox1->TabStop = false;
			this->pictureBox1->Click += gcnew System::EventHandler(this, &formMain::pictureBox1_Click);
			this->pictureBox1->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &formMain::pictureBox1_Paint);
			this->pictureBox1->MouseClick += gcnew System::Windows::Forms::MouseEventHandler(this, &formMain::pictureBox1_MouseClick);
			// 
			// btnTerminarTurno
			// 
			this->btnTerminarTurno->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnTerminarTurno->Location = System::Drawing::Point(869, 12);
			this->btnTerminarTurno->Name = L"btnTerminarTurno";
			this->btnTerminarTurno->Size = System::Drawing::Size(140, 32);
			this->btnTerminarTurno->TabIndex = 1;
			this->btnTerminarTurno->Text = L"Terminar Turno";
			this->btnTerminarTurno->UseVisualStyleBackColor = true;
			this->btnTerminarTurno->Click += gcnew System::EventHandler(this, &formMain::btnTerminarTurno_Click);
			// 
			// btnVerTerrenos
			// 
			this->btnVerTerrenos->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnVerTerrenos->Location = System::Drawing::Point(743, 12);
			this->btnVerTerrenos->Name = L"btnVerTerrenos";
			this->btnVerTerrenos->Size = System::Drawing::Size(120, 32);
			this->btnVerTerrenos->TabIndex = 4;
			this->btnVerTerrenos->Text = L"Ver Terrenos (T)";
			this->btnVerTerrenos->UseVisualStyleBackColor = true;
			this->btnVerTerrenos->Click += gcnew System::EventHandler(this, &formMain::btnVerTerrenos_Click);
			// 
			// btnVolver
			// 
			this->btnVolver->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnVolver->Location = System::Drawing::Point(653, 12);
			this->btnVolver->Name = L"btnVolver";
			this->btnVolver->Size = System::Drawing::Size(84, 32);
			this->btnVolver->TabIndex = 5;
			this->btnVolver->Text = L"Volver";
			this->btnVolver->UseVisualStyleBackColor = true;
			this->btnVolver->Click += gcnew System::EventHandler(this, &formMain::btnVolver_Click);
			// 
			// lblTurno
			// 
			this->lblTurno->AutoSize = true;
			this->lblTurno->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblTurno->Location = System::Drawing::Point(53, 47);
			this->lblTurno->Name = L"lblTurno";
			this->lblTurno->Size = System::Drawing::Size(194, 17);
			this->lblTurno->TabIndex = 2;
			this->lblTurno->Text = L"TURNO: EQUIPO 1 (Azul)";
			// 
			// lblInfoUnidad
			// 
			this->lblInfoUnidad->AutoSize = true;
			this->lblInfoUnidad->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblInfoUnidad->Location = System::Drawing::Point(53, 69);
			this->lblInfoUnidad->Name = L"lblInfoUnidad";
			this->lblInfoUnidad->Size = System::Drawing::Size(248, 15);
			this->lblInfoUnidad->TabIndex = 3;
			this->lblInfoUnidad->Text = L"Selecciona una unidad para mover o atacar.";
			// 
			// pictureBox2
			// 
			this->pictureBox2->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pictureBox2->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox2.Image")));
			this->pictureBox2->Location = System::Drawing::Point(0, 0);
			this->pictureBox2->Margin = System::Windows::Forms::Padding(2);
			this->pictureBox2->Name = L"pictureBox2";
			this->pictureBox2->Size = System::Drawing::Size(1066, 627);
			this->pictureBox2->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			this->pictureBox2->TabIndex = 0;
			this->pictureBox2->TabStop = false;
			this->pictureBox2->Click += gcnew System::EventHandler(this, &formMain::pictureBox2_Click);
			// 
			// formMain
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1066, 627);
			this->Controls->Add(this->lblInfoUnidad);
			this->Controls->Add(this->lblTurno);
			this->Controls->Add(this->btnVolver);
			this->Controls->Add(this->btnVerTerrenos);
			this->Controls->Add(this->btnTerminarTurno);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->pictureBox2);
			this->Name = L"formMain";
			this->Text = L"formMain";
			this->Load += gcnew System::EventHandler(this, &formMain::formMain_Load);
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &formMain::formMain_KeyDown);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox2))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private: System::Void formMain_Load(System::Object^ sender, System::EventArgs^ e) {
	}

		   void pictureBox1_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e)
		   {
			   if (pictureBox1->Image == nullptr || tablero == nullptr)
				   return;

			   int filas = tablero->ObtenerFilas();
			   int columnas = tablero->ObtenerColumnas();

			   float anchoImagen = (float)pictureBox1->Image->Width;
			   float altoImagen = (float)pictureBox1->Image->Height;
			   float escalaX = (float)pictureBox1->ClientSize.Width / anchoImagen;
			   float escalaY = (float)pictureBox1->ClientSize.Height / altoImagen;

			   float escala = Math::Min(escalaX, escalaY);

			   float desplazamientoX =
				   (pictureBox1->ClientSize.Width - anchoImagen * escala) / 2.0f;

			   float desplazamientoY =
				   (pictureBox1->ClientSize.Height - altoImagen * escala) / 2.0f;

			   float anchoCasilla = (float)tablero->ObtenerAnchoCasilla();
			   float altoCasilla = (float)tablero->ObtenerAltoCasilla();

			   if (anchoCasilla <= 0 || altoCasilla <= 0)
			   {
				   anchoCasilla = anchoImagen / columnas;
				   altoCasilla = altoImagen / filas;
			   }

			   float anchoVisual = anchoCasilla * escala;
			   float altoVisual = altoCasilla * escala;

			   // 0. Capa opcional de visualizacion de terrenos y costes de PM (tecla T o boton)
			   if (mostrarTerrenos)
			   {
				   SolidBrush^ brCalle = gcnew SolidBrush(Color::FromArgb(85, 210, 210, 210));
				   SolidBrush^ brCesped = gcnew SolidBrush(Color::FromArgb(75, 80, 200, 80));
				   SolidBrush^ brAgua = gcnew SolidBrush(Color::FromArgb(95, 30, 144, 255));
				   SolidBrush^ brAguaProfunda = gcnew SolidBrush(Color::FromArgb(135, 10, 45, 130));
				   SolidBrush^ brArena = gcnew SolidBrush(Color::FromArgb(95, 235, 195, 75));
				   SolidBrush^ brEdificio = gcnew SolidBrush(Color::FromArgb(105, 160, 82, 45));

				   for (int f = 0; f < filas; f++)
				   {
					   for (int c = 0; c < columnas; c++)
					   {
						   Casilla* casilla = tablero->ObtenerCasilla(f, c);
						   if (casilla == nullptr)
							   continue;

						   float x = desplazamientoX + c * anchoVisual;
						   float y = desplazamientoY + f * altoVisual;

						   TipoTerreno t = casilla->ObtenerTerreno();
						   if (t == CALLE)
						   {
							   e->Graphics->FillRectangle(brCalle, x, y, anchoVisual, altoVisual);
						   }
						   else if (t == CESPED)
						   {
							   e->Graphics->FillRectangle(brCesped, x, y, anchoVisual, altoVisual);
						   }
						   else if (t == AGUA)
						   {
							   e->Graphics->FillRectangle(brAgua, x, y, anchoVisual, altoVisual);
						   }
						   else if (t == AGUA_PROFUNDA)
						   {
							   e->Graphics->FillRectangle(brAguaProfunda, x, y, anchoVisual, altoVisual);
						   }
						   else if (t == ARENA)
						   {
							   e->Graphics->FillRectangle(brArena, x, y, anchoVisual, altoVisual);
						   }
						   else
						   {
							   e->Graphics->FillRectangle(brEdificio, x, y, anchoVisual, altoVisual);
						   }
					   }
				   }

				   delete brEdificio;
				   delete brArena;
				   delete brAguaProfunda;
				   delete brAgua;
				   delete brCesped;
				   delete brCalle;
			   }

			   // 1. Dibujar casillas alcanzables (azul) y enemigos atacables en cruz (rojo)
			   SolidBrush^ pincelMovimiento = gcnew SolidBrush(Color::FromArgb(95, 50, 160, 255));
			   SolidBrush^ pincelAtaque = gcnew SolidBrush(Color::FromArgb(120, 235, 50, 50));
			   Pen^ bordeAtaque = gcnew Pen(Color::Red, 2.0f);

			   for (int f = 0; f < filas; f++)
			   {
				   for (int c = 0; c < columnas; c++)
				   {
					   Casilla* casilla = tablero->ObtenerCasilla(f, c);
					   if (casilla == nullptr)
						   continue;

					   float x = desplazamientoX + c * anchoVisual;
					   float y = desplazamientoY + f * altoVisual;

					   if (casilla->EsAlcanzable())
					   {
						   e->Graphics->FillRectangle(pincelMovimiento, x, y, anchoVisual, altoVisual);
					   }

					   if (casilla->EsAtacable())
					   {
						   e->Graphics->FillRectangle(pincelAtaque, x, y, anchoVisual, altoVisual);
						   e->Graphics->DrawRectangle(bordeAtaque, x + 1.0f, y + 1.0f, anchoVisual - 2.0f, altoVisual - 2.0f);
					   }
				   }
			   }

			   delete bordeAtaque;
			   delete pincelAtaque;
			   delete pincelMovimiento;

			   // 2. Dibujar todas las unidades vivas de ambos equipos
			   if (unidadesEquipo0 != nullptr)
			   {
				   for (size_t i = 0; i < unidadesEquipo0->size(); i++)
				   {
					   DibujarUnidadConEstado(e->Graphics, (*unidadesEquipo0)[i], desplazamientoX, desplazamientoY, anchoVisual, altoVisual);
				   }
			   }

			   if (unidadesEquipo1 != nullptr)
			   {
				   for (size_t i = 0; i < unidadesEquipo1->size(); i++)
				   {
					   DibujarUnidadConEstado(e->Graphics, (*unidadesEquipo1)[i], desplazamientoX, desplazamientoY, anchoVisual, altoVisual);
				   }
			   }

			   // 3. Dibujar cuadricula si esta activa
			   if (!mostrarGrid && !mostrarTerrenos)
				   return;

			   Pen^ lapiz = gcnew Pen(Color::FromArgb(180, Color::White), 1.0f);

			   for (int f = 0; f <= filas; f++)
			   {
				   float y = desplazamientoY + f * altoVisual;

				   e->Graphics->DrawLine(
					   lapiz,
					   desplazamientoX,
					   y,
					   desplazamientoX + columnas * anchoVisual,
					   y
				   );
			   }

			   for (int c = 0; c <= columnas; c++)
			   {
				   float x = desplazamientoX + c * anchoVisual;

				   e->Graphics->DrawLine(
					   lapiz,
					   x,
					   desplazamientoY,
					   x,
					   desplazamientoY + filas * altoVisual
				   );
			   }

			   delete lapiz;

			   if (filaSeleccionada >= 0 && columnaSeleccionada >= 0)
			   {
				   SolidBrush^ pincel = gcnew SolidBrush(
					   Color::FromArgb(100, Color::LightGray)
				   );

				   float x = desplazamientoX + columnaSeleccionada * anchoVisual;
				   float y = desplazamientoY + filaSeleccionada * altoVisual;

				   e->Graphics->FillRectangle(
					   pincel,
					   x,
					   y,
					   anchoVisual,
					   altoVisual
				   );

				   delete pincel;
			   }
		   }

	private: System::Void formMain_Paint()
	{
	}

	private: System::Void pictureBox1_Click(System::Object^ sender, System::EventArgs^ e) {
	}

	private: System::Void btnVolver_Click(System::Object^ sender, System::EventArgs^ e) {
		esperandoCierreLoreFinal = false;
		this->Close();
	}

	private: System::Void btnVerTerrenos_Click(System::Object^ sender, System::EventArgs^ e) {
		mostrarTerrenos = !mostrarTerrenos;
		pictureBox1->Invalidate();
	}

	private: System::Void formMain_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
		if (visorLore != nullptr && visorLore->Visible)
		{
			if (e->KeyCode == Keys::Space || e->KeyCode == Keys::Enter)
			{
				visorLore->AvanzarTexto();
				e->Handled = true;
			}
			return;
		}

		if (e->KeyCode == Keys::T)
		{
			mostrarTerrenos = !mostrarTerrenos;
			pictureBox1->Invalidate();
		}

		// Tecla 7 (fila superior o teclado numerico): ganar el nivel automaticamente
		if (e->KeyCode == Keys::D7 || e->KeyCode == Keys::NumPad7)
		{
			GanarNivelAutomatico();
			e->Handled = true;
		}
	}

	private: System::Void btnTerminarTurno_Click(System::Object^ sender, System::EventArgs^ e) {
		if (nivelFinalizado || tablero == nullptr)
			return;

		if (visorLore != nullptr && visorLore->Visible)
			return;

		// Finaliza turno del equipo actual (suma +1 atrincheramiento a unidades que no se movieron)
		if (turnoActual == 0)
		{
			tablero->FinalizarTurnoEquipo(*unidadesEquipo0);
			turnoActual = 1;
			tablero->IniciarTurnoEquipo(*unidadesEquipo1);
		}
		else
		{
			tablero->FinalizarTurnoEquipo(*unidadesEquipo1);
			turnoActual = 0;
			tablero->IniciarTurnoEquipo(*unidadesEquipo0);
		}

		unidadSeleccionada = nullptr;
		filaSeleccionada = -1;
		columnaSeleccionada = -1;

		ActualizarEtiquetasEstado(L"Nuevo turno iniciado. Unidades quietas ganaron +5% defensa.");
		pictureBox1->Invalidate();
	}

	private: System::Void pictureBox1_MouseClick(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
		if (nivelFinalizado || pictureBox1->Image == nullptr || tablero == nullptr)
			return;

		if (visorLore != nullptr && visorLore->Visible)
			return;

		float anchoImagen = (float)pictureBox1->Image->Width;
		float altoImagen = (float)pictureBox1->Image->Height;

		float escalaX = (float)pictureBox1->ClientSize.Width / anchoImagen;
		float escalaY = (float)pictureBox1->ClientSize.Height / altoImagen;

		float escala = Math::Min(escalaX, escalaY);

		float desplazamientoX =
			(pictureBox1->ClientSize.Width - anchoImagen * escala) / 2.0f;

		float desplazamientoY =
			(pictureBox1->ClientSize.Height - altoImagen * escala) / 2.0f;

		float xImagen = (e->X - desplazamientoX) / escala;
		float yImagen = (e->Y - desplazamientoY) / escala;

		if (xImagen < 0 || yImagen < 0 ||
			xImagen >= anchoImagen || yImagen >= altoImagen)
			return;
		mostrarGrid = true;

		int filas = tablero->ObtenerFilas();
		int columnas = tablero->ObtenerColumnas();

		float anchoCasilla = (float)tablero->ObtenerAnchoCasilla();
		float altoCasilla = (float)tablero->ObtenerAltoCasilla();

		if (anchoCasilla <= 0 || altoCasilla <= 0)
		{
			anchoCasilla = anchoImagen / columnas;
			altoCasilla = altoImagen / filas;
		}

		int columna = (int)(xImagen / anchoCasilla);
		int fila = (int)(yImagen / altoCasilla);

		filaSeleccionada = fila;
		columnaSeleccionada = columna;

		Casilla* casillaClick = tablero->ObtenerCasilla(fila, columna);
		if (casillaClick != nullptr)
		{
			String^ infoTerreno = ObtenerTextoTerreno(casillaClick->ObtenerTerreno());

			// Si hay una unidad propia seleccionada, evaluar ataque en cruz o movimiento
			if (unidadSeleccionada != nullptr && unidadSeleccionada->EstaVivo())
			{
				if (casillaClick->EsAtacable() && casillaClick->EstaOcupada())
				{
					Militar* enemigo = (Militar*)casillaClick->ObtenerOcupante();
					ResultadoCombate res = tablero->AtacarEnCruz(unidadSeleccionada, enemigo);

					if (res.valido)
					{
						String^ resumenCombate = String::Format(
							L"Combate: -{0} PV al enemigo | Contraataque: -{1} PV",
							res.danioAlDefensor,
							res.danioAlAtacante
						);

						if (res.defensorEliminado)
						{
							int curacion = 10;
							if (unidadSeleccionada->ObtenerTipo() == TANQUE)
							{
								curacion = 15;
							}
							resumenCombate = String::Format(
								L"Enemigo eliminado (-{0} PV). Curacion por baja: +{1} PV.",
								res.danioAlDefensor,
								curacion
							);
						}
						else if (res.atacanteEliminado)
						{
							resumenCombate = String::Format(
								L"Tu unidad cayo en el contraataque (-{0} PV).",
								res.danioAlAtacante
							);
							unidadSeleccionada = nullptr;
						}

						ActualizarEtiquetasEstado(resumenCombate);
						VerificarVictoria();
						pictureBox1->Invalidate();
						return;
					}
				}
				else if (casillaClick->EsAlcanzable() && !casillaClick->EstaOcupada())
				{
					if (tablero->MoverUnidad(unidadSeleccionada, fila, columna))
					{
						ActualizarEtiquetasEstado(String::Format(L"Movido a {0}. Si hay enemigos en cruz puedes atacar.", infoTerreno));
						pictureBox1->Invalidate();
						return;
					}
				}
			}

			// Seleccionar otra unidad aliada o inspeccionar unidad enemiga
			if (casillaClick->EstaOcupada())
			{
				Militar* ocupante = (Militar*)casillaClick->ObtenerOcupante();
				if (ocupante != nullptr && ocupante->EstaVivo())
				{
					if (ocupante->ObtenerEquipo() == turnoActual)
					{
						unidadSeleccionada = ocupante;
						tablero->CalcularOpcionesUnidad(unidadSeleccionada);
						ActualizarEtiquetasEstado(String::Format(L"{0} | Azules: mover | Rojas: atacar.", infoTerreno));
					}
					else
					{
						unidadSeleccionada = nullptr;
						tablero->LimpiarEstadosCasillas();
						String^ nombreEnemigo = gcnew String(ocupante->ObtenerNombre().c_str());
						ActualizarEtiquetasEstado(String::Format(
							L"Enemigo ({0}) en {1} | PV: {2}/{3} | Atrinch: +{4}%",
							nombreEnemigo,
							infoTerreno,
							ocupante->ObtenerVida(),
							ocupante->ObtenerVidaMax(),
							ocupante->ObtenerTurnosAtrincherado() * 5
						));
					}
				}
			}
			else
			{
				unidadSeleccionada = nullptr;
				tablero->LimpiarEstadosCasillas();
				ActualizarEtiquetasEstado(String::Format(L"Casilla [{0},{1}]: {2}", fila, columna, infoTerreno));
			}
		}

		pictureBox1->Invalidate();

		System::Diagnostics::Debug::WriteLine(
			String::Format("Fila: {0} | Columna: {1}", fila, columna)
		);
	}
	private: System::Void pictureBox2_Click(System::Object^ sender, System::EventArgs^ e) {
	}
	};
}