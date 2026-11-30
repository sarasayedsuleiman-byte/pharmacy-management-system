#pragma once
#include "Dashboard.h"
using namespace MySql::Data::MySqlClient;
namespace SmartPharmacyUI {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Collections::Generic;
	using namespace System::Security::Cryptography;
	using namespace System::Text;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			CenterLoginPanels();
			failCount = gcnew Dictionary<String^, int>();
			lockUntil = gcnew Dictionary<String^, DateTime>();
			EnsureSecuritySchema();
		}

	protected:
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::ContextMenuStrip^ contextMenuStrip1;
		   // Login controls
	private: System::Windows::Forms::TextBox^ textBox2;
	private: System::Windows::Forms::TextBox^ textBox3;
	private: System::Windows::Forms::Button^ button1;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::Panel^ panel2;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::TextBox^ textBox4;
	private: System::Windows::Forms::Button^ btnRegister;
	private: System::Windows::Forms::Button^ btnChangePass;
		   // Register Panel
	private: System::Windows::Forms::Panel^ panelRegister;
	private: System::Windows::Forms::TextBox^ txtRegUser;
	private: System::Windows::Forms::TextBox^ txtRegPass;
	private: System::Windows::Forms::TextBox^ txtRegEmail;
	private: System::Windows::Forms::Button^ btnDoRegister;
	private: System::Windows::Forms::Button^ btnBackToLogin;
	private: System::Windows::Forms::Label^ lblRegTitle;
		   // Change Password Panel
	private: System::Windows::Forms::Panel^ panelChangePass;
	private: System::Windows::Forms::TextBox^ txtCPUser;
	private: System::Windows::Forms::TextBox^ txtCPOldPass;
	private: System::Windows::Forms::TextBox^ txtCPNewPass;
	private: System::Windows::Forms::TextBox^ txtCPEmail;
	private: System::Windows::Forms::Button^ btnDoChangePass;
	private: System::Windows::Forms::Button^ btnBackToLogin2;
	private: System::Windows::Forms::Label^ lblCPTitle;

	private: System::ComponentModel::IContainer^ components;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->components = (gcnew System::ComponentModel::Container());
			   System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(MyForm::typeid));
			   this->contextMenuStrip1 = (gcnew System::Windows::Forms::ContextMenuStrip(this->components));
			   this->textBox2 = (gcnew System::Windows::Forms::TextBox());
			   this->textBox3 = (gcnew System::Windows::Forms::TextBox());
			   this->button1 = (gcnew System::Windows::Forms::Button());
			   this->btnRegister = (gcnew System::Windows::Forms::Button());
			   this->btnChangePass = (gcnew System::Windows::Forms::Button());
			   this->panel1 = (gcnew System::Windows::Forms::Panel());
			   this->panel2 = (gcnew System::Windows::Forms::Panel());
			   this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			   this->textBox4 = (gcnew System::Windows::Forms::TextBox());
			   this->panelRegister = (gcnew System::Windows::Forms::Panel());
			   this->lblRegTitle = (gcnew System::Windows::Forms::Label());
			   this->txtRegUser = (gcnew System::Windows::Forms::TextBox());
			   this->txtRegPass = (gcnew System::Windows::Forms::TextBox());
			   this->txtRegEmail = (gcnew System::Windows::Forms::TextBox());
			   this->btnDoRegister = (gcnew System::Windows::Forms::Button());
			   this->btnBackToLogin = (gcnew System::Windows::Forms::Button());
			   this->panelChangePass = (gcnew System::Windows::Forms::Panel());
			   this->lblCPTitle = (gcnew System::Windows::Forms::Label());
			   this->txtCPUser = (gcnew System::Windows::Forms::TextBox());
			   this->txtCPOldPass = (gcnew System::Windows::Forms::TextBox());
			   this->txtCPNewPass = (gcnew System::Windows::Forms::TextBox());
			   this->txtCPEmail = (gcnew System::Windows::Forms::TextBox());
			   this->btnDoChangePass = (gcnew System::Windows::Forms::Button());
			   this->btnBackToLogin2 = (gcnew System::Windows::Forms::Button());

			   this->panel1->SuspendLayout();
			   this->panel2->SuspendLayout();
			   this->panelRegister->SuspendLayout();
			   this->panelChangePass->SuspendLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			   this->SuspendLayout();

			   // contextMenuStrip1
			   this->contextMenuStrip1->ImageScalingSize = System::Drawing::Size(24, 24);
			   this->contextMenuStrip1->Name = L"contextMenuStrip1";
			   this->contextMenuStrip1->Size = System::Drawing::Size(61, 4);

			   // textBox2 — Username
			   this->textBox2->BackColor = System::Drawing::Color::FromArgb(232, 240, 248);
			   this->textBox2->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->textBox2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12));
			   this->textBox2->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->textBox2->Location = System::Drawing::Point(65, 210);
			   this->textBox2->Name = L"textBox2";
			   this->textBox2->Size = System::Drawing::Size(390, 36);
			   this->textBox2->TabIndex = 1;
			   this->textBox2->Text = L"username";
			   this->textBox2->TextAlign = System::Windows::Forms::HorizontalAlignment::Center;
			   this->textBox2->Enter += gcnew System::EventHandler(this, &MyForm::textBox2_Enter);
			   this->textBox2->Leave += gcnew System::EventHandler(this, &MyForm::textBox2_Leave);

			   // textBox3 — Password
			   this->textBox3->BackColor = System::Drawing::Color::FromArgb(232, 240, 248);
			   this->textBox3->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->textBox3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12));
			   this->textBox3->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->textBox3->Location = System::Drawing::Point(65, 265);
			   this->textBox3->Name = L"textBox3";
			   this->textBox3->Size = System::Drawing::Size(390, 36);
			   this->textBox3->TabIndex = 2;
			   this->textBox3->Text = L"password";
			   this->textBox3->TextAlign = System::Windows::Forms::HorizontalAlignment::Center;
			   this->textBox3->Enter += gcnew System::EventHandler(this, &MyForm::textBox3_Enter);
			   this->textBox3->Leave += gcnew System::EventHandler(this, &MyForm::textBox3_Leave);

			   // button1 — Login
			   this->button1->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->button1->Cursor = System::Windows::Forms::Cursors::Hand;
			   this->button1->FlatAppearance->BorderSize = 0;
			   this->button1->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->button1->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->button1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13, System::Drawing::FontStyle::Bold));
			   this->button1->ForeColor = System::Drawing::Color::White;
			   this->button1->Location = System::Drawing::Point(65, 320);
			   this->button1->Name = L"button1";
			   this->button1->Size = System::Drawing::Size(390, 50);
			   this->button1->TabIndex = 0;
			   this->button1->Text = L"Login";
			   this->button1->UseVisualStyleBackColor = false;
			   this->button1->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);

			   // btnRegister
			   this->btnRegister->BackColor = System::Drawing::Color::Transparent;
			   this->btnRegister->FlatAppearance->BorderSize = 0;
			   this->btnRegister->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnRegister->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			   this->btnRegister->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->btnRegister->Location = System::Drawing::Point(65, 380);
			   this->btnRegister->Name = L"btnRegister";
			   this->btnRegister->Size = System::Drawing::Size(180, 32);
			   this->btnRegister->TabIndex = 3;
			   this->btnRegister->Text = L"Create Account";
			   this->btnRegister->UseVisualStyleBackColor = false;
			   this->btnRegister->Click += gcnew System::EventHandler(this, &MyForm::btnRegister_Click);

			   // btnChangePass
			   this->btnChangePass->BackColor = System::Drawing::Color::Transparent;
			   this->btnChangePass->FlatAppearance->BorderSize = 0;
			   this->btnChangePass->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnChangePass->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			   this->btnChangePass->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->btnChangePass->Location = System::Drawing::Point(275, 380);
			   this->btnChangePass->Name = L"btnChangePass";
			   this->btnChangePass->Size = System::Drawing::Size(180, 32);
			   this->btnChangePass->TabIndex = 4;
			   this->btnChangePass->Text = L"Change Password";
			   this->btnChangePass->UseVisualStyleBackColor = false;
			   this->btnChangePass->Click += gcnew System::EventHandler(this, &MyForm::btnChangePass_Click);

			   // pictureBox1
			   this->pictureBox1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.Image")));
			   this->pictureBox1->Location = System::Drawing::Point(185, 20);
			   this->pictureBox1->Name = L"pictureBox1";
			   this->pictureBox1->Size = System::Drawing::Size(110, 100);
			   this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			   this->pictureBox1->TabIndex = 3;
			   this->pictureBox1->TabStop = false;

			   // textBox4 — Welcome Back
			   this->textBox4->BackColor = System::Drawing::Color::White;
			   this->textBox4->BorderStyle = System::Windows::Forms::BorderStyle::None;
			   this->textBox4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 22, System::Drawing::FontStyle::Bold));
			   this->textBox4->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->textBox4->Location = System::Drawing::Point(20, 140);
			   this->textBox4->Name = L"textBox4";
			   this->textBox4->Size = System::Drawing::Size(480, 48);
			   this->textBox4->TabIndex = 6;
			   this->textBox4->Text = L"Welcome Back";
			   this->textBox4->TextAlign = System::Windows::Forms::HorizontalAlignment::Center;
			   this->textBox4->ReadOnly = true;

			   // panel1 — Login Card
			   this->panel1->BackColor = System::Drawing::Color::White;
			   this->panel1->Location = System::Drawing::Point(314, 120);
			   this->panel1->Name = L"panel1";
			   this->panel1->Size = System::Drawing::Size(520, 430);
			   this->panel1->TabIndex = 6;
			   this->panel1->Controls->Add(this->textBox4);
			   this->panel1->Controls->Add(this->button1);
			   this->panel1->Controls->Add(this->btnRegister);
			   this->panel1->Controls->Add(this->btnChangePass);
			   this->panel1->Controls->Add(this->pictureBox1);
			   this->panel1->Controls->Add(this->textBox3);
			   this->panel1->Controls->Add(this->textBox2);

			   // ===== REGISTER PANEL =====
			   this->panelRegister->BackColor = System::Drawing::Color::White;
			   this->panelRegister->Location = System::Drawing::Point(314, 120);
			   this->panelRegister->Name = L"panelRegister";
			   this->panelRegister->Size = System::Drawing::Size(520, 450);
			   this->panelRegister->TabIndex = 7;
			   this->panelRegister->Visible = false;
			   this->panelRegister->Controls->Add(this->lblRegTitle);
			   this->panelRegister->Controls->Add(this->txtRegUser);
			   this->panelRegister->Controls->Add(this->txtRegPass);
			   this->panelRegister->Controls->Add(this->txtRegEmail);
			   this->panelRegister->Controls->Add(this->btnDoRegister);
			   this->panelRegister->Controls->Add(this->btnBackToLogin);

			   this->lblRegTitle->AutoSize = true;
			   this->lblRegTitle->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, System::Drawing::FontStyle::Bold));
			   this->lblRegTitle->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblRegTitle->Location = System::Drawing::Point(140, 25);
			   this->lblRegTitle->Text = L"Create Account";

			   this->txtRegUser->BackColor = System::Drawing::Color::FromArgb(232, 240, 248);
			   this->txtRegUser->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtRegUser->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtRegUser->ForeColor = System::Drawing::Color::Gray;
			   this->txtRegUser->Location = System::Drawing::Point(65, 100);
			   this->txtRegUser->Size = System::Drawing::Size(390, 34);
			   this->txtRegUser->Text = L"Username";
			   this->txtRegUser->TextAlign = System::Windows::Forms::HorizontalAlignment::Center;
			   this->txtRegUser->Enter += gcnew System::EventHandler(this, &MyForm::txtRegUser_Enter);
			   this->txtRegUser->Leave += gcnew System::EventHandler(this, &MyForm::txtRegUser_Leave);

			   this->txtRegPass->BackColor = System::Drawing::Color::FromArgb(232, 240, 248);
			   this->txtRegPass->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtRegPass->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtRegPass->ForeColor = System::Drawing::Color::Gray;
			   this->txtRegPass->Location = System::Drawing::Point(65, 155);
			   this->txtRegPass->Size = System::Drawing::Size(390, 34);
			   this->txtRegPass->Text = L"Password";
			   this->txtRegPass->TextAlign = System::Windows::Forms::HorizontalAlignment::Center;
			   this->txtRegPass->Enter += gcnew System::EventHandler(this, &MyForm::txtRegPass_Enter);
			   this->txtRegPass->Leave += gcnew System::EventHandler(this, &MyForm::txtRegPass_Leave);

			   this->txtRegEmail->BackColor = System::Drawing::Color::FromArgb(232, 240, 248);
			   this->txtRegEmail->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtRegEmail->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtRegEmail->ForeColor = System::Drawing::Color::Gray;
			   this->txtRegEmail->Location = System::Drawing::Point(65, 210);
			   this->txtRegEmail->Size = System::Drawing::Size(390, 34);
			   this->txtRegEmail->Text = L"Email";
			   this->txtRegEmail->TextAlign = System::Windows::Forms::HorizontalAlignment::Center;
			   this->txtRegEmail->Enter += gcnew System::EventHandler(this, &MyForm::txtRegEmail_Enter);
			   this->txtRegEmail->Leave += gcnew System::EventHandler(this, &MyForm::txtRegEmail_Leave);

			   this->btnDoRegister->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->btnDoRegister->FlatAppearance->BorderSize = 0;
			   this->btnDoRegister->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnDoRegister->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13, System::Drawing::FontStyle::Bold));
			   this->btnDoRegister->ForeColor = System::Drawing::Color::White;
			   this->btnDoRegister->Location = System::Drawing::Point(65, 275);
			   this->btnDoRegister->Size = System::Drawing::Size(390, 50);
			   this->btnDoRegister->Text = L"Register";
			   this->btnDoRegister->UseVisualStyleBackColor = false;
			   this->btnDoRegister->Click += gcnew System::EventHandler(this, &MyForm::btnDoRegister_Click);

			   this->btnBackToLogin->BackColor = System::Drawing::Color::Transparent;
			   this->btnBackToLogin->FlatAppearance->BorderSize = 0;
			   this->btnBackToLogin->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnBackToLogin->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			   this->btnBackToLogin->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->btnBackToLogin->Location = System::Drawing::Point(175, 340);
			   this->btnBackToLogin->Size = System::Drawing::Size(170, 32);
			   this->btnBackToLogin->Text = L"Back to Login";
			   this->btnBackToLogin->UseVisualStyleBackColor = false;
			   this->btnBackToLogin->Click += gcnew System::EventHandler(this, &MyForm::btnBackToLogin_Click);

			   // ===== CHANGE PASSWORD PANEL =====
			   this->panelChangePass->BackColor = System::Drawing::Color::White;
			   this->panelChangePass->Location = System::Drawing::Point(314, 120);
			   this->panelChangePass->Name = L"panelChangePass";
			   this->panelChangePass->Size = System::Drawing::Size(520, 480);
			   this->panelChangePass->TabIndex = 8;
			   this->panelChangePass->Visible = false;
			   this->panelChangePass->Controls->Add(this->lblCPTitle);
			   this->panelChangePass->Controls->Add(this->txtCPUser);
			   this->panelChangePass->Controls->Add(this->txtCPOldPass);
			   this->panelChangePass->Controls->Add(this->txtCPNewPass);
			   this->panelChangePass->Controls->Add(this->txtCPEmail);
			   this->panelChangePass->Controls->Add(this->btnDoChangePass);
			   this->panelChangePass->Controls->Add(this->btnBackToLogin2);

			   this->lblCPTitle->AutoSize = true;
			   this->lblCPTitle->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, System::Drawing::FontStyle::Bold));
			   this->lblCPTitle->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblCPTitle->Location = System::Drawing::Point(110, 25);
			   this->lblCPTitle->Text = L"Change Password";

			   this->txtCPUser->BackColor = System::Drawing::Color::FromArgb(232, 240, 248);
			   this->txtCPUser->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtCPUser->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtCPUser->ForeColor = System::Drawing::Color::Gray;
			   this->txtCPUser->Location = System::Drawing::Point(65, 95);
			   this->txtCPUser->Size = System::Drawing::Size(390, 34);
			   this->txtCPUser->Text = L"Username";
			   this->txtCPUser->TextAlign = System::Windows::Forms::HorizontalAlignment::Center;
			   this->txtCPUser->Enter += gcnew System::EventHandler(this, &MyForm::txtCPUser_Enter);
			   this->txtCPUser->Leave += gcnew System::EventHandler(this, &MyForm::txtCPUser_Leave);

			   this->txtCPEmail->BackColor = System::Drawing::Color::FromArgb(232, 240, 248);
			   this->txtCPEmail->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtCPEmail->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtCPEmail->ForeColor = System::Drawing::Color::Gray;
			   this->txtCPEmail->Location = System::Drawing::Point(65, 150);
			   this->txtCPEmail->Size = System::Drawing::Size(390, 34);
			   this->txtCPEmail->Text = L"Email";
			   this->txtCPEmail->TextAlign = System::Windows::Forms::HorizontalAlignment::Center;
			   this->txtCPEmail->Enter += gcnew System::EventHandler(this, &MyForm::txtCPEmail_Enter);
			   this->txtCPEmail->Leave += gcnew System::EventHandler(this, &MyForm::txtCPEmail_Leave);

			   this->txtCPOldPass->BackColor = System::Drawing::Color::FromArgb(232, 240, 248);
			   this->txtCPOldPass->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtCPOldPass->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtCPOldPass->ForeColor = System::Drawing::Color::Gray;
			   this->txtCPOldPass->Location = System::Drawing::Point(65, 205);
			   this->txtCPOldPass->Size = System::Drawing::Size(390, 34);
			   this->txtCPOldPass->Text = L"Old Password";
			   this->txtCPOldPass->TextAlign = System::Windows::Forms::HorizontalAlignment::Center;
			   this->txtCPOldPass->Enter += gcnew System::EventHandler(this, &MyForm::txtCPOldPass_Enter);
			   this->txtCPOldPass->Leave += gcnew System::EventHandler(this, &MyForm::txtCPOldPass_Leave);

			   this->txtCPNewPass->BackColor = System::Drawing::Color::FromArgb(232, 240, 248);
			   this->txtCPNewPass->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtCPNewPass->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtCPNewPass->ForeColor = System::Drawing::Color::Gray;
			   this->txtCPNewPass->Location = System::Drawing::Point(65, 260);
			   this->txtCPNewPass->Size = System::Drawing::Size(390, 34);
			   this->txtCPNewPass->Text = L"New Password";
			   this->txtCPNewPass->TextAlign = System::Windows::Forms::HorizontalAlignment::Center;
			   this->txtCPNewPass->Enter += gcnew System::EventHandler(this, &MyForm::txtCPNewPass_Enter);
			   this->txtCPNewPass->Leave += gcnew System::EventHandler(this, &MyForm::txtCPNewPass_Leave);

			   this->btnDoChangePass->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->btnDoChangePass->FlatAppearance->BorderSize = 0;
			   this->btnDoChangePass->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnDoChangePass->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13, System::Drawing::FontStyle::Bold));
			   this->btnDoChangePass->ForeColor = System::Drawing::Color::White;
			   this->btnDoChangePass->Location = System::Drawing::Point(65, 320);
			   this->btnDoChangePass->Size = System::Drawing::Size(390, 50);
			   this->btnDoChangePass->Text = L"Change Password";
			   this->btnDoChangePass->UseVisualStyleBackColor = false;
			   this->btnDoChangePass->Click += gcnew System::EventHandler(this, &MyForm::btnDoChangePass_Click);

			   this->btnBackToLogin2->BackColor = System::Drawing::Color::Transparent;
			   this->btnBackToLogin2->FlatAppearance->BorderSize = 0;
			   this->btnBackToLogin2->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnBackToLogin2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			   this->btnBackToLogin2->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->btnBackToLogin2->Location = System::Drawing::Point(175, 385);
			   this->btnBackToLogin2->Size = System::Drawing::Size(170, 32);
			   this->btnBackToLogin2->Text = L"Back to Login";
			   this->btnBackToLogin2->UseVisualStyleBackColor = false;
			   this->btnBackToLogin2->Click += gcnew System::EventHandler(this, &MyForm::btnBackToLogin2_Click);

			   // panel2 — الخلفية الخضراء
			   this->panel2->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->panel2->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->panel2->Location = System::Drawing::Point(0, 0);
			   this->panel2->Name = L"panel2";
			   this->panel2->Size = System::Drawing::Size(1079, 721);
			   this->panel2->TabIndex = 3;
			   this->panel2->Controls->Add(this->panelChangePass);
			   this->panel2->Controls->Add(this->panelRegister);
			   this->panel2->Controls->Add(this->panel1);
			   this->panel2->Resize += gcnew System::EventHandler(this, &MyForm::panel2_Resize);

			   // MyForm
			   this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->ClientSize = System::Drawing::Size(1079, 721);
			   this->Controls->Add(this->panel2);
			   this->Name = L"MyForm";
			   this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			   this->Text = L"Smart Pharmacy - Login";
			   this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			   this->panel1->ResumeLayout(false);
			   this->panel1->PerformLayout();
			   this->panel2->ResumeLayout(false);
			   this->panelRegister->ResumeLayout(false);
			   this->panelRegister->PerformLayout();
			   this->panelChangePass->ResumeLayout(false);
			   this->panelChangePass->PerformLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			   this->ResumeLayout(false);
			   this->PerformLayout();
		   }
#pragma endregion

		   // ===== CENTERING (login/register/change-password cards) =====
	private: System::Void CenterLoginPanels() {
		int x1 = (panel2->Width - panel1->Width) / 2;
		int y1 = (panel2->Height - panel1->Height) / 2;
		panel1->Location = System::Drawing::Point(x1, y1);

		int x2 = (panel2->Width - panelRegister->Width) / 2;
		int y2 = (panel2->Height - panelRegister->Height) / 2;
		panelRegister->Location = System::Drawing::Point(x2, y2);

		int x3 = (panel2->Width - panelChangePass->Width) / 2;
		int y3 = (panel2->Height - panelChangePass->Height) / 2;
		panelChangePass->Location = System::Drawing::Point(x3, y3);
	}

	private: System::Void panel2_Resize(System::Object^ sender, System::EventArgs^ e) {
		CenterLoginPanels();
	}

		   // ===== SECURITY: password hashing (SHA-256 + random salt), lockout, audit log =====
	private: Dictionary<String^, int>^ failCount;
	private: Dictionary<String^, DateTime>^ lockUntil;
	private: literal int MaxAttempts = 5;
	private: literal int LockMinutes = 5;

	private: String^ HashPassword(String^ pw, String^ salt) {
		SHA256^ sha = SHA256::Create();
		array<Byte>^ bytes = sha->ComputeHash(Encoding::UTF8->GetBytes(salt + pw));
		return BitConverter::ToString(bytes)->Replace("-", "")->ToLower();
	}

	private: String^ MakeStoredPassword(String^ pw) {
		array<Byte>^ s = gcnew array<Byte>(16);
		RandomNumberGenerator^ rng = RandomNumberGenerator::Create();
		rng->GetBytes(s);
		String^ salt = BitConverter::ToString(s)->Replace("-", "")->ToLower();
		return "sha256$" + salt + "$" + HashPassword(pw, salt);
	}

		   // Accepts hashed passwords; also accepts old plain-text ones (upgraded to hash on next login)
	private: bool VerifyPassword(String^ pw, String^ stored) {
		if (stored->StartsWith("sha256$")) {
			array<String^>^ parts = stored->Split('$');
			if (parts->Length != 3) return false;
			return HashPassword(pw, parts[1]) == parts[2];
		}
		return stored == pw;
	}

	private: System::Void EnsureSecuritySchema() {
		try {
			MySqlConnection^ c = gcnew MySqlConnection("datasource=localhost;port=3306;username=root;password=;database=pharmacy_db");
			c->Open();
			MySqlCommand^ a = gcnew MySqlCommand("ALTER TABLE users MODIFY password VARCHAR(255) NOT NULL", c);
			a->ExecuteNonQuery();
			MySqlCommand^ b = gcnew MySqlCommand(
				"CREATE TABLE IF NOT EXISTS login_attempts ("
				"id INT AUTO_INCREMENT PRIMARY KEY, username VARCHAR(100), success TINYINT(1), "
				"attempt_time DATETIME DEFAULT CURRENT_TIMESTAMP)", c);
			b->ExecuteNonQuery();
			c->Close();
		}
		catch (Exception^) {}
	}

	private: System::Void LogAttempt(String^ user, bool ok) {
		try {
			MySqlConnection^ c = gcnew MySqlConnection("datasource=localhost;port=3306;username=root;password=;database=pharmacy_db");
			c->Open();
			MySqlCommand^ cmd = gcnew MySqlCommand("INSERT INTO login_attempts (username, success) VALUES (@u, @s)", c);
			cmd->Parameters->AddWithValue("@u", user);
			cmd->Parameters->AddWithValue("@s", ok ? 1 : 0);
			cmd->ExecuteNonQuery();
			c->Close();
		}
		catch (Exception^) {}
	}

		   // ===== LOGIN =====
	private: System::Void textBox2_Enter(System::Object^ sender, System::EventArgs^ e) {
		if (textBox2->Text == "username") { textBox2->Text = ""; textBox2->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122); }
	}
	private: System::Void textBox2_Leave(System::Object^ sender, System::EventArgs^ e) {
		if (String::IsNullOrWhiteSpace(textBox2->Text)) { textBox2->Text = "username"; textBox2->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122); }
	}
	private: System::Void textBox3_Enter(System::Object^ sender, System::EventArgs^ e) {
		if (textBox3->Text == "password") { textBox3->Text = ""; textBox3->PasswordChar = '*'; textBox3->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122); }
	}
	private: System::Void textBox3_Leave(System::Object^ sender, System::EventArgs^ e) {
		if (String::IsNullOrWhiteSpace(textBox3->Text)) { textBox3->PasswordChar = '\0'; textBox3->Text = "password"; textBox3->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122); }
	}

	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ userText = textBox2->Text;
		String^ passText = textBox3->Text;

		if (userText == "username" || passText == "password" ||
			String::IsNullOrWhiteSpace(userText) || String::IsNullOrWhiteSpace(passText)) {
			MessageBox::Show(this, "Please enter username and password!", "Warning",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		String^ key = userText->Trim()->ToLower();
		if (lockUntil->ContainsKey(key) && DateTime::Now < lockUntil[key]) {
			int mins = (int)Math::Ceiling((lockUntil[key] - DateTime::Now).TotalMinutes);
			MessageBox::Show(this, "Account temporarily locked after too many failed attempts.\nTry again in " + mins + " minute(s).",
				"Account Locked", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			conn->Open();

			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT username, role, password FROM users WHERE username=@u",
				conn);

			cmd->Parameters->AddWithValue("@u", userText);

			MySqlDataReader^ reader = cmd->ExecuteReader();

			bool ok = false;
			String^ userRole = "";
			String^ storedPass = "";
			if (reader->Read()) {
				storedPass = reader["password"]->ToString();
				userRole = reader["role"]->ToString();
				ok = VerifyPassword(passText, storedPass);
			}
			reader->Close();

			if (ok) {
				// Upgrade legacy plain-text password to salted hash
				if (!storedPass->StartsWith("sha256$")) {
					MySqlCommand^ up = gcnew MySqlCommand("UPDATE users SET password=@p WHERE username=@u", conn);
					up->Parameters->AddWithValue("@p", MakeStoredPassword(passText));
					up->Parameters->AddWithValue("@u", userText);
					up->ExecuteNonQuery();
				}
				conn->Close();
				failCount->Remove(key);
				lockUntil->Remove(key);
				LogAttempt(userText, true);

				this->Hide();

				// Pass the role to Dashboard
				Dashboard^ dash = gcnew Dashboard(userRole);
				dash->ShowDialog();

				Application::Exit();
			}
			else {
				conn->Close();
				LogAttempt(userText, false);

				int n = failCount->ContainsKey(key) ? failCount[key] + 1 : 1;
				failCount[key] = n;
				if (n >= MaxAttempts) {
					lockUntil[key] = DateTime::Now.AddMinutes(LockMinutes);
					failCount->Remove(key);
					MessageBox::Show(this, "Too many failed attempts. Account locked for " + LockMinutes + " minutes.",
						"Account Locked", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				}
				else {
					MessageBox::Show(this, "Invalid username or password!\nAttempts left: " + (MaxAttempts - n), "Error",
						MessageBoxButtons::OK, MessageBoxIcon::Error);
				}
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show("DB Error: " + ex->Message);
		}
	}

		   // ===== NAVIGATION =====
	private: System::Void btnRegister_Click(System::Object^ sender, System::EventArgs^ e) {
		panel1->Visible = false;
		panelRegister->Visible = true;
		panelChangePass->Visible = false;
	}
	private: System::Void btnChangePass_Click(System::Object^ sender, System::EventArgs^ e) {
		panel1->Visible = false;
		panelRegister->Visible = false;
		panelChangePass->Visible = true;
	}
	private: System::Void btnBackToLogin_Click(System::Object^ sender, System::EventArgs^ e) {
		panel1->Visible = true;
		panelRegister->Visible = false;
		panelChangePass->Visible = false;
	}
	private: System::Void btnBackToLogin2_Click(System::Object^ sender, System::EventArgs^ e) {
		panel1->Visible = true;
		panelRegister->Visible = false;
		panelChangePass->Visible = false;
	}

		   // ===== REGISTER =====
	private: System::Void txtRegUser_Enter(System::Object^ sender, System::EventArgs^ e) {
		if (txtRegUser->Text == "Username") { txtRegUser->Text = ""; txtRegUser->ForeColor = System::Drawing::Color::Black; }
	}
	private: System::Void txtRegUser_Leave(System::Object^ sender, System::EventArgs^ e) {
		if (txtRegUser->Text == "") { txtRegUser->Text = "Username"; txtRegUser->ForeColor = System::Drawing::Color::Gray; }
	}
	private: System::Void txtRegPass_Enter(System::Object^ sender, System::EventArgs^ e) {
		if (txtRegPass->Text == "Password") { txtRegPass->Text = ""; txtRegPass->PasswordChar = '*'; txtRegPass->ForeColor = System::Drawing::Color::Black; }
	}
	private: System::Void txtRegPass_Leave(System::Object^ sender, System::EventArgs^ e) {
		if (txtRegPass->Text == "") { txtRegPass->PasswordChar = '\0'; txtRegPass->Text = "Password"; txtRegPass->ForeColor = System::Drawing::Color::Gray; }
	}
	private: System::Void txtRegEmail_Enter(System::Object^ sender, System::EventArgs^ e) {
		if (txtRegEmail->Text == "Email") { txtRegEmail->Text = ""; txtRegEmail->ForeColor = System::Drawing::Color::Black; }
	}
	private: System::Void txtRegEmail_Leave(System::Object^ sender, System::EventArgs^ e) {
		if (txtRegEmail->Text == "") { txtRegEmail->Text = "Email"; txtRegEmail->ForeColor = System::Drawing::Color::Gray; }
	}

	private: System::Void btnDoRegister_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtRegUser->Text == "Username" || txtRegUser->Text->Trim() == "" ||
			txtRegPass->Text == "Password" || txtRegPass->Text->Trim() == "") {
			MessageBox::Show("Please fill username and password!", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			conn->Open();
			String^ email = (txtRegEmail->Text == "Email") ? "" : txtRegEmail->Text;
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"INSERT INTO users (username, password, email, role) "
				"VALUES (@u, @p, @e, 'Cashier')", conn);

			cmd->Parameters->AddWithValue("@u", txtRegUser->Text);
			cmd->Parameters->AddWithValue("@p", MakeStoredPassword(txtRegPass->Text));
			cmd->Parameters->AddWithValue("@e", email);
			cmd->ExecuteNonQuery();
			conn->Close();
			MessageBox::Show("Account created successfully! You can now login.", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
			txtRegUser->Text = "Username"; txtRegUser->ForeColor = System::Drawing::Color::Gray;
			txtRegPass->Text = "Password"; txtRegPass->PasswordChar = '\0'; txtRegPass->ForeColor = System::Drawing::Color::Gray;
			txtRegEmail->Text = "Email"; txtRegEmail->ForeColor = System::Drawing::Color::Gray;
			panel1->Visible = true;
			panelRegister->Visible = false;
		}
		catch (Exception^ ex) {
			if (ex->Message->Contains("Duplicate"))
				MessageBox::Show("Username already exists!", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
			else
				MessageBox::Show("Error: " + ex->Message);
		}
	}

		   // ===== CHANGE PASSWORD =====
	private: System::Void txtCPUser_Enter(System::Object^ sender, System::EventArgs^ e) {
		if (txtCPUser->Text == "Username") { txtCPUser->Text = ""; txtCPUser->ForeColor = System::Drawing::Color::Black; }
	}
	private: System::Void txtCPUser_Leave(System::Object^ sender, System::EventArgs^ e) {
		if (txtCPUser->Text == "") { txtCPUser->Text = "Username"; txtCPUser->ForeColor = System::Drawing::Color::Gray; }
	}
	private: System::Void txtCPEmail_Enter(System::Object^ sender, System::EventArgs^ e) {
		if (txtCPEmail->Text == "Email") { txtCPEmail->Text = ""; txtCPEmail->ForeColor = System::Drawing::Color::Black; }
	}
	private: System::Void txtCPEmail_Leave(System::Object^ sender, System::EventArgs^ e) {
		if (txtCPEmail->Text == "") { txtCPEmail->Text = "Email"; txtCPEmail->ForeColor = System::Drawing::Color::Gray; }
	}
	private: System::Void txtCPOldPass_Enter(System::Object^ sender, System::EventArgs^ e) {
		if (txtCPOldPass->Text == "Old Password") { txtCPOldPass->Text = ""; txtCPOldPass->PasswordChar = '*'; txtCPOldPass->ForeColor = System::Drawing::Color::Black; }
	}
	private: System::Void txtCPOldPass_Leave(System::Object^ sender, System::EventArgs^ e) {
		if (txtCPOldPass->Text == "") { txtCPOldPass->PasswordChar = '\0'; txtCPOldPass->Text = "Old Password"; txtCPOldPass->ForeColor = System::Drawing::Color::Gray; }
	}
	private: System::Void txtCPNewPass_Enter(System::Object^ sender, System::EventArgs^ e) {
		if (txtCPNewPass->Text == "New Password") { txtCPNewPass->Text = ""; txtCPNewPass->PasswordChar = '*'; txtCPNewPass->ForeColor = System::Drawing::Color::Black; }
	}
	private: System::Void txtCPNewPass_Leave(System::Object^ sender, System::EventArgs^ e) {
		if (txtCPNewPass->Text == "") { txtCPNewPass->PasswordChar = '\0'; txtCPNewPass->Text = "New Password"; txtCPNewPass->ForeColor = System::Drawing::Color::Gray; }
	}

	private: System::Void btnDoChangePass_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtCPUser->Text == "Username" || txtCPUser->Text->Trim() == "" ||
			txtCPOldPass->Text == "Old Password" || txtCPOldPass->Text->Trim() == "" ||
			txtCPNewPass->Text == "New Password" || txtCPNewPass->Text->Trim() == "") {
			MessageBox::Show("Please fill all fields!", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			conn->Open();
			String^ email = (txtCPEmail->Text == "Email") ? "" : txtCPEmail->Text;
			MySqlCommand^ checkCmd = gcnew MySqlCommand(
				"SELECT password FROM users WHERE username=@u", conn);
			checkCmd->Parameters->AddWithValue("@u", txtCPUser->Text);
			MySqlDataReader^ reader = checkCmd->ExecuteReader();
			bool validOld = reader->Read() && VerifyPassword(txtCPOldPass->Text, reader["password"]->ToString());
			if (!validOld) {
				reader->Close();
				conn->Close();
				MessageBox::Show("Invalid username or old password!", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
				return;
			}
			reader->Close();
			MySqlCommand^ updateCmd = gcnew MySqlCommand(
				"UPDATE users SET password=@newp, email=@e WHERE username=@u", conn);
			updateCmd->Parameters->AddWithValue("@newp", MakeStoredPassword(txtCPNewPass->Text));
			updateCmd->Parameters->AddWithValue("@e", email);
			updateCmd->Parameters->AddWithValue("@u", txtCPUser->Text);
			updateCmd->ExecuteNonQuery();
			conn->Close();
			MessageBox::Show("Password changed successfully!", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
			txtCPUser->Text = "Username"; txtCPUser->ForeColor = System::Drawing::Color::Gray;
			txtCPOldPass->Text = "Old Password"; txtCPOldPass->PasswordChar = '\0'; txtCPOldPass->ForeColor = System::Drawing::Color::Gray;
			txtCPNewPass->Text = "New Password"; txtCPNewPass->PasswordChar = '\0'; txtCPNewPass->ForeColor = System::Drawing::Color::Gray;
			txtCPEmail->Text = "Email"; txtCPEmail->ForeColor = System::Drawing::Color::Gray;
			panel1->Visible = true;
			panelChangePass->Visible = false;
		}
		catch (Exception^ ex) { MessageBox::Show("Error: " + ex->Message); }
	}
	};
}
