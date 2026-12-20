#pragma once
#include <iostream>
#include <vector>
#include "LoreEvent.h"
#include <string>
#include <msclr/marshal_cppstd.h>

namespace warstrategy {
	using namespace std;

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Resumen de LoreViewer
	/// </summary>
	public ref class LoreViewer : public System::Windows::Forms::UserControl
	{
	private:
		cli::array<System::String^>^ paginas;
		int indiceTexto;
		System::Collections::Generic::List<System::String^>^ colaTitulos;
		System::Collections::Generic::List<System::String^>^ colaTextos;
		System::Collections::Generic::List<System::String^>^ colaImagenes;

		void DividirTexto(System::String^ texto)
		{
			System::Collections::Generic::List<System::String^>^ lista =
				gcnew System::Collections::Generic::List<System::String^>();

			int ancho = lblTexto->ClientSize.Width;
			int alto = lblTexto->ClientSize.Height;

			if (ancho <= 20)
			{
				ancho = 760;
			}
			if (alto <= 20)
			{
				alto = 140;
			}

			System::Drawing::Size espacioMedicion(ancho, 100000);

			System::Windows::Forms::TextFormatFlags opciones =
				System::Windows::Forms::TextFormatFlags::WordBreak |
				System::Windows::Forms::TextFormatFlags::TextBoxControl;

			int inicio = 0;

			while (inicio < texto->Length)
			{
				int fin = inicio + 1;
				int ultimoCorte = -1;

				while (fin <= texto->Length)
				{
					System::String^ candidato =
						texto->Substring(inicio, fin - inicio);

					System::Drawing::Size medida =
						TextRenderer::MeasureText(
							candidato,
							lblTexto->Font,
							espacioMedicion,
							opciones
						);

					if (medida.Height > alto)
						break;

					if (System::Char::IsWhiteSpace(texto[fin - 1]))
						ultimoCorte = fin;

					fin++;
				}

				if (fin > texto->Length)
				{
					lista->Add(texto->Substring(inicio));
					break;
				}

				int corte;

				if (ultimoCorte > inicio)
					corte = ultimoCorte;
				else
					corte = fin - 1;

				if (corte <= inicio)
					corte = inicio + 1;

				lista->Add(texto->Substring(inicio, corte - inicio));
				inicio = corte;
			}

			paginas = lista->ToArray();
		}

		void CargarEnPantalla(System::String^ titulo, System::String^ textoCompleto, System::String^ ruta)
		{
			lblNombre->Text = titulo;
			DividirTexto(textoCompleto);

			indiceTexto = 0;
			if (paginas->Length > 0)
			{
				lblTexto->Text = paginas[indiceTexto];
			}
			else
			{
				lblTexto->Text = L"";
			}

			if (pictureBox1->Image != nullptr)
			{
				delete pictureBox1->Image;
				pictureBox1->Image = nullptr;
			}

			if (!System::String::IsNullOrEmpty(ruta) && System::IO::File::Exists(ruta))
			{
				pictureBox1->Image = Image::FromFile(ruta);
				pictureBox1->SizeMode = PictureBoxSizeMode::Zoom;
			}

			this->Visible = true;
			this->BringToFront();
		}

	public:
		LoreViewer(void)
		{
			InitializeComponent();
			colaTitulos = gcnew System::Collections::Generic::List<System::String^>();
			colaTextos = gcnew System::Collections::Generic::List<System::String^>();
			colaImagenes = gcnew System::Collections::Generic::List<System::String^>();
			this->Visible = false;
		}

		void AjustarTamano(int anchoContenedor)
		{
			this->Width = anchoContenedor;
			this->Height = 260;

			int anchoImagen = 210;
			int margen = 16;

			pictureBox1->Size = System::Drawing::Size(anchoImagen, 232);
			pictureBox1->Location = System::Drawing::Point(anchoContenedor - anchoImagen - margen, 14);

			lblTexto->Width = anchoContenedor - anchoImagen - (margen * 3);
			lblTexto->Height = 140;
			btnContinuar->Location = System::Drawing::Point(17, 222);
		}

		void MostrarEvento(LoreEvent* evento)
		{
			if (evento == nullptr)
				return;

			colaTitulos->Clear();
			colaTextos->Clear();
			colaImagenes->Clear();

			System::String^ titulo =
				msclr::interop::marshal_as<System::String^>(evento->titulo);

			System::String^ textoCompleto =
				msclr::interop::marshal_as<System::String^>(evento->texto);

			System::String^ ruta =
				msclr::interop::marshal_as<System::String^>(evento->imagePath);

			CargarEnPantalla(titulo, textoCompleto, ruta);
		}

		void EncolarEvento(LoreEvent* evento)
		{
			if (evento == nullptr)
				return;

			System::String^ titulo =
				msclr::interop::marshal_as<System::String^>(evento->titulo);

			System::String^ textoCompleto =
				msclr::interop::marshal_as<System::String^>(evento->texto);

			System::String^ ruta =
				msclr::interop::marshal_as<System::String^>(evento->imagePath);

			if (!this->Visible)
			{
				CargarEnPantalla(titulo, textoCompleto, ruta);
			}
			else
			{
				colaTitulos->Add(titulo);
				colaTextos->Add(textoCompleto);
				colaImagenes->Add(ruta);
			}
		}

		void AvanzarTexto()
		{
			if (paginas != nullptr && indiceTexto + 1 < paginas->Length)
			{
				indiceTexto++;
				lblTexto->Text = paginas[indiceTexto];
				return;
			}

			if (colaTitulos->Count > 0)
			{
				System::String^ sigTitulo = colaTitulos[0];
				System::String^ sigTexto = colaTextos[0];
				System::String^ sigRuta = colaImagenes[0];

				colaTitulos->RemoveAt(0);
				colaTextos->RemoveAt(0);
				colaImagenes->RemoveAt(0);

				CargarEnPantalla(sigTitulo, sigTexto, sigRuta);
				return;
			}

			this->Visible = false;
		}

	protected:
		~LoreViewer()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::Label^ lblNombre;
	private: System::Windows::Forms::Label^ lblTexto;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::Button^ btnContinuar;
	private: System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->lblNombre = (gcnew System::Windows::Forms::Label());
			   this->lblTexto = (gcnew System::Windows::Forms::Label());
			   this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			   this->btnContinuar = (gcnew System::Windows::Forms::Button());
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			   this->SuspendLayout();
			   // 
			   // lblNombre
			   // 
			   this->lblNombre->AutoSize = true;
			   this->lblNombre->Font = (gcnew System::Drawing::Font(L"MS Gothic", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->lblNombre->ForeColor = System::Drawing::SystemColors::Control;
			   this->lblNombre->Location = System::Drawing::Point(13, 13);
			   this->lblNombre->Name = L"lblNombre";
			   this->lblNombre->Size = System::Drawing::Size(88, 24);
			   this->lblNombre->TabIndex = 0;
			   this->lblNombre->Text = L"Evento";
			   this->lblNombre->Click += gcnew System::EventHandler(this, &LoreViewer::lblNombre_Click);
			   // 
			   // lblTexto
			   // 
			   this->lblTexto->BackColor = System::Drawing::Color::Transparent;
			   this->lblTexto->Font = (gcnew System::Drawing::Font(L"MS Gothic", 13.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->lblTexto->ForeColor = System::Drawing::SystemColors::Control;
			   this->lblTexto->Location = System::Drawing::Point(14, 57);
			   this->lblTexto->Name = L"lblTexto";
			   this->lblTexto->Size = System::Drawing::Size(709, 118);
			   this->lblTexto->TabIndex = 1;
			   this->lblTexto->Click += gcnew System::EventHandler(this, &LoreViewer::lblTexto_Click);
			   // 
			   // pictureBox1
			   // 
			   this->pictureBox1->Location = System::Drawing::Point(863, 7);
			   this->pictureBox1->Name = L"pictureBox1";
			   this->pictureBox1->Size = System::Drawing::Size(125, 222);
			   this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			   this->pictureBox1->TabIndex = 2;
			   this->pictureBox1->TabStop = false;
			   // 
			   // btnContinuar
			   // 
			   this->btnContinuar->BackColor = System::Drawing::Color::Transparent;
			   this->btnContinuar->Cursor = System::Windows::Forms::Cursors::Hand;
			   this->btnContinuar->FlatAppearance->BorderColor = System::Drawing::Color::White;
			   this->btnContinuar->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnContinuar->Font = (gcnew System::Drawing::Font(L"MS Gothic", 10.5F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->btnContinuar->ForeColor = System::Drawing::SystemColors::ControlLight;
			   this->btnContinuar->Location = System::Drawing::Point(16, 205);
			   this->btnContinuar->Name = L"btnContinuar";
			   this->btnContinuar->Size = System::Drawing::Size(98, 22);
			   this->btnContinuar->TabIndex = 3;
			   this->btnContinuar->Text = L"Continuar >";
			   this->btnContinuar->UseVisualStyleBackColor = false;
			   this->btnContinuar->Click += gcnew System::EventHandler(this, &LoreViewer::button1_Click);
			   // 
			   // LoreViewer
			   // 
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
			   this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(35)), static_cast<System::Int32>(static_cast<System::Byte>(43)),
				   static_cast<System::Int32>(static_cast<System::Byte>(36)));
			   this->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->Controls->Add(this->btnContinuar);
			   this->Controls->Add(this->pictureBox1);
			   this->Controls->Add(this->lblTexto);
			   this->Controls->Add(this->lblNombre);
			   this->Name = L"LoreViewer";
			   this->Size = System::Drawing::Size(828, 245);
			   this->Load += gcnew System::EventHandler(this, &LoreViewer::LoreViewer_Load);
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			   this->ResumeLayout(false);
			   this->PerformLayout();

		   }
#pragma endregion
	private: System::Void lblNombre_Click(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
		AvanzarTexto();
	}
	private: System::Void LoreViewer_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void lblTexto_Click(System::Object^ sender, System::EventArgs^ e) {
	}
	};
}