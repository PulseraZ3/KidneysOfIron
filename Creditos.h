
#pragma once

namespace warstrategy {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class Creditos : public System::Windows::Forms::Form
    {
    public:
        Creditos(void)
        {
            InitializeComponent();
        }

    protected:
        ~Creditos()
        {
            if (components != nullptr)
                delete components;
        }

    private:
        System::Windows::Forms::Label^ lblTitulo;
        System::Windows::Forms::Label^ lblSubtitulo;
        System::Windows::Forms::Label^ lblLinea;
        System::Windows::Forms::Label^ lblSeccion;
        System::Windows::Forms::Label^ lblIntegrante1;
        System::Windows::Forms::Label^ lblIntegrante2;
        System::Windows::Forms::Label^ lblIntegrante3;
        System::Windows::Forms::Label^ lblPie;
        System::Windows::Forms::Button^ button1;

        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code

        void InitializeComponent(void)
        {
            this->components =
                gcnew System::ComponentModel::Container();

            this->lblTitulo =
                gcnew System::Windows::Forms::Label();

            this->lblSubtitulo =
                gcnew System::Windows::Forms::Label();

            this->lblLinea =
                gcnew System::Windows::Forms::Label();

            this->lblSeccion =
                gcnew System::Windows::Forms::Label();

            this->lblIntegrante1 =
                gcnew System::Windows::Forms::Label();

            this->lblIntegrante2 =
                gcnew System::Windows::Forms::Label();

            this->lblIntegrante3 =
                gcnew System::Windows::Forms::Label();

            this->lblPie =
                gcnew System::Windows::Forms::Label();

            this->button1 =
                gcnew System::Windows::Forms::Button();

            this->SuspendLayout();

            // =====================================
            // TITULO PRINCIPAL
            // =====================================

            this->lblTitulo->AutoSize = false;
            this->lblTitulo->Location =
                System::Drawing::Point(80, 55);

            this->lblTitulo->Size =
                System::Drawing::Size(640, 55);

            this->lblTitulo->Text =
                L"CREDITOS";

            this->lblTitulo->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 23,
                    System::Drawing::FontStyle::Bold
                );

            this->lblTitulo->ForeColor =
                System::Drawing::Color::FromArgb(222, 220, 199);

            this->lblTitulo->TextAlign =
                System::Drawing::ContentAlignment::MiddleCenter;

            // =====================================
            // SUBTITULO
            // =====================================

            this->lblSubtitulo->AutoSize = false;
            this->lblSubtitulo->Location =
                System::Drawing::Point(80, 112);

            this->lblSubtitulo->Size =
                System::Drawing::Size(640, 30);

            this->lblSubtitulo->Text =
                L"WARSTRATEGY";

            this->lblSubtitulo->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 9,
                    System::Drawing::FontStyle::Bold
                );

            this->lblSubtitulo->ForeColor =
                System::Drawing::Color::FromArgb(145, 153, 129);

            this->lblSubtitulo->TextAlign =
                System::Drawing::ContentAlignment::MiddleCenter;

            // =====================================
            // LINEA DECORATIVA
            // =====================================

            this->lblLinea->AutoSize = false;
            this->lblLinea->Location =
                System::Drawing::Point(140, 160);

            this->lblLinea->Size =
                System::Drawing::Size(520, 2);

            this->lblLinea->BackColor =
                System::Drawing::Color::FromArgb(105, 119, 79);

            // =====================================
            // SECCION DE INTEGRANTES
            // =====================================

            this->lblSeccion->AutoSize = false;
            this->lblSeccion->Location =
                System::Drawing::Point(140, 205);

            this->lblSeccion->Size =
                System::Drawing::Size(520, 35);

            this->lblSeccion->Text =
                L"AUTORES";

            this->lblSeccion->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 12,
                    System::Drawing::FontStyle::Bold
                );

            this->lblSeccion->ForeColor =
                System::Drawing::Color::FromArgb(179, 186, 151);

            this->lblSeccion->TextAlign =
                System::Drawing::ContentAlignment::MiddleCenter;

            // =====================================
            // INTEGRANTE 1
            // =====================================

            this->lblIntegrante1->AutoSize = false;
            this->lblIntegrante1->Location =
                System::Drawing::Point(140, 270);

            this->lblIntegrante1->Size =
                System::Drawing::Size(520, 45);

            this->lblIntegrante1->Text =
                L"01   |   CAMILO LINO";

            this->lblIntegrante1->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 14,
                    System::Drawing::FontStyle::Bold
                );

            this->lblIntegrante1->ForeColor =
                System::Drawing::Color::FromArgb(220, 222, 209);

            this->lblIntegrante1->TextAlign =
                System::Drawing::ContentAlignment::MiddleCenter;

            // =====================================
            // INTEGRANTE 2
            // =====================================

            this->lblIntegrante2->AutoSize = false;
            this->lblIntegrante2->Location =
                System::Drawing::Point(140, 330);

            this->lblIntegrante2->Size =
                System::Drawing::Size(520, 45);

            this->lblIntegrante2->Text =
                L"02   |   LEONARDO JIMENEZ";

            this->lblIntegrante2->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 14,
                    System::Drawing::FontStyle::Bold
                );

            this->lblIntegrante2->ForeColor =
                System::Drawing::Color::FromArgb(220, 222, 209);

            this->lblIntegrante2->TextAlign =
                System::Drawing::ContentAlignment::MiddleCenter;

            // =====================================
            // INTEGRANTE 3
            // =====================================

            this->lblIntegrante3->AutoSize = false;
            this->lblIntegrante3->Location =
                System::Drawing::Point(140, 390);

            this->lblIntegrante3->Size =
                System::Drawing::Size(520, 45);

            this->lblIntegrante3->Text =
                L"03   |   MAYUMI CASAS";

            this->lblIntegrante3->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 14,
                    System::Drawing::FontStyle::Bold
                );

            this->lblIntegrante3->ForeColor =
                System::Drawing::Color::FromArgb(220, 222, 209);

            this->lblIntegrante3->TextAlign =
                System::Drawing::ContentAlignment::MiddleCenter;

            // =====================================
            // PIE DE FORMULARIO
            // =====================================

            this->lblPie->AutoSize = false;
            this->lblPie->Location =
                System::Drawing::Point(100, 465);

            this->lblPie->Size =
                System::Drawing::Size(600, 25);

            this->lblPie->Text =
                L"";

            this->lblPie->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 8,
                    System::Drawing::FontStyle::Bold
                );

            this->lblPie->ForeColor =
                System::Drawing::Color::FromArgb(112, 122, 101);

            this->lblPie->TextAlign =
                System::Drawing::ContentAlignment::MiddleCenter;

            // =====================================
            // BOTON VOLVER
            // =====================================

            this->button1->Location =
                System::Drawing::Point(535, 515);

            this->button1->Size =
                System::Drawing::Size(165, 42);

            this->button1->Text = L"VOLVER";

            this->button1->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 9,
                    System::Drawing::FontStyle::Bold
                );

            this->button1->BackColor =
                System::Drawing::Color::FromArgb(66, 78, 57);

            this->button1->ForeColor =
                System::Drawing::Color::FromArgb(225, 225, 210);

            this->button1->FlatStyle =
                System::Windows::Forms::FlatStyle::Flat;

            this->button1->FlatAppearance->BorderColor =
                System::Drawing::Color::FromArgb(105, 119, 79);

            this->button1->FlatAppearance->BorderSize = 1;

            this->button1->Cursor =
                System::Windows::Forms::Cursors::Hand;

            this->button1->UseVisualStyleBackColor = false;

            this->button1->Click +=
                gcnew System::EventHandler(
                    this,
                    &Creditos::button1_Click
                );

    

            this->AutoScaleDimensions =
                System::Drawing::SizeF(8, 16);

            this->AutoScaleMode =
                System::Windows::Forms::AutoScaleMode::Font;

            this->BackColor =
                System::Drawing::Color::FromArgb(27, 32, 28);

            this->ClientSize =
                System::Drawing::Size(800, 590);

            this->Controls->Add(this->lblTitulo);
            this->Controls->Add(this->lblSubtitulo);
            this->Controls->Add(this->lblLinea);
            this->Controls->Add(this->lblSeccion);
            this->Controls->Add(this->lblIntegrante1);
            this->Controls->Add(this->lblIntegrante2);
            this->Controls->Add(this->lblIntegrante3);
            this->Controls->Add(this->lblPie);
            this->Controls->Add(this->button1);

            this->FormBorderStyle =
                System::Windows::Forms::FormBorderStyle::FixedSingle;

            this->MaximizeBox = false;

            this->StartPosition =
                System::Windows::Forms::FormStartPosition::CenterScreen;

            this->Name = L"Creditos";
            this->Text = L":)";

            this->ResumeLayout(false);
        }

#pragma endregion

    private:
        System::Void button1_Click(
            System::Object^ sender,
            System::EventArgs^ e)
        {
            this->Close();
        }
    };
}
