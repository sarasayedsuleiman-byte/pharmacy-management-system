#pragma once

namespace SmartPharmacyUI {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Summary for ManageUsers
	/// </summary>
	public ref class ManageUsers : public System::Windows::Forms::Form
	{
	public:
		ManageUsers(void)
		{
			InitializeComponent();
			LoadUsers();
		}

	private:
		// Load users from database
		void LoadUsers()
		{
			try
			{
				String^ connString =
					"datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";

				MySqlConnection^ conn =
					gcnew MySqlConnection(connString);

				MySqlDataAdapter^ da =
					gcnew MySqlDataAdapter(
						"SELECT id, username, email, role FROM users",
						conn
					);

				DataTable^ dt = gcnew DataTable();

				da->Fill(dt);

				dgvUsers->DataSource = dt;

				// Make ID column hidden
				if (dgvUsers->Columns->Contains("id"))
				{
					dgvUsers->Columns["id"]->Visible = false;
				}
			}
			catch (Exception^ ex)
			{
				MessageBox::Show(
					"Error loading users: " + ex->Message,
					"Database Error",
					MessageBoxButtons::OK,
					MessageBoxIcon::Error
				);
			}
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~ManageUsers()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::DataGridView^ dgvUsers;
		System::Windows::Forms::ComboBox^ cmbRole;
		System::Windows::Forms::Button^ btnUpdateRole;
		System::Windows::Forms::Label^ lblRole;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code

		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->dgvUsers = (gcnew System::Windows::Forms::DataGridView());
			this->cmbRole = (gcnew System::Windows::Forms::ComboBox());
			this->btnUpdateRole = (gcnew System::Windows::Forms::Button());
			this->lblRole = (gcnew System::Windows::Forms::Label());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(
				this->dgvUsers))->BeginInit();

			this->SuspendLayout();

			// 
			// dgvUsers
			// 
			this->dgvUsers->AllowUserToAddRows = false;
			this->dgvUsers->AllowUserToDeleteRows = false;
			this->dgvUsers->AutoSizeColumnsMode =
				System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;

			this->dgvUsers->ColumnHeadersHeightSizeMode =
				System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;

			this->dgvUsers->Location =
				System::Drawing::Point(30, 80);

			this->dgvUsers->MultiSelect = false;
			this->dgvUsers->Name = L"dgvUsers";
			this->dgvUsers->ReadOnly = true;
			this->dgvUsers->RowHeadersWidth = 62;
			this->dgvUsers->RowTemplate->Height = 28;

			this->dgvUsers->SelectionMode =
				System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;

			this->dgvUsers->Size =
				System::Drawing::Size(1000, 450);

			this->dgvUsers->TabIndex = 0;

			// 
			// lblRole
			// 
			this->lblRole->AutoSize = true;

			this->lblRole->Location =
				System::Drawing::Point(30, 30);

			this->lblRole->Name = L"lblRole";

			this->lblRole->Size =
				System::Drawing::Size(90, 20);

			this->lblRole->TabIndex = 1;
			this->lblRole->Text = L"Select Role:";

			// 
			// cmbRole
			// 
			this->cmbRole->FormattingEnabled = true;

			this->cmbRole->Items->AddRange(
				gcnew cli::array< System::Object^ >(2)
			{
				L"Pharmacist",
					L"Cashier"
			}
			);

			this->cmbRole->Location =
				System::Drawing::Point(130, 27);

			this->cmbRole->Name = L"cmbRole";

			this->cmbRole->Size =
				System::Drawing::Size(220, 28);

			this->cmbRole->TabIndex = 2;

			// 
			// btnUpdateRole
			// 
			this->btnUpdateRole->Location =
				System::Drawing::Point(370, 27);

			this->btnUpdateRole->Name =
				L"btnUpdateRole";

			this->btnUpdateRole->Size =
				System::Drawing::Size(150, 30);

			this->btnUpdateRole->TabIndex = 3;

			this->btnUpdateRole->Text =
				L"Update Role";

			this->btnUpdateRole->UseVisualStyleBackColor = true;

			this->btnUpdateRole->Click +=
				gcnew System::EventHandler(
					this,
					&ManageUsers::btnUpdateRole_Click
				);

			// 
			// ManageUsers
			// 
			this->AutoScaleDimensions =
				System::Drawing::SizeF(9, 20);

			this->AutoScaleMode =
				System::Windows::Forms::AutoScaleMode::Font;

			this->ClientSize =
				System::Drawing::Size(1060, 570);

			this->Controls->Add(this->btnUpdateRole);
			this->Controls->Add(this->cmbRole);
			this->Controls->Add(this->lblRole);
			this->Controls->Add(this->dgvUsers);

			this->Name = L"ManageUsers";
			this->StartPosition =
				System::Windows::Forms::FormStartPosition::CenterScreen;

			this->Text = L"Manage Users";

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(
				this->dgvUsers))->EndInit();

			this->ResumeLayout(false);
			this->PerformLayout();
		}

#pragma endregion

	private:
		System::Void btnUpdateRole_Click(
			System::Object^ sender,
			System::EventArgs^ e)
		{
			try
			{
				// Check that a user is selected
				if (dgvUsers->SelectedRows->Count == 0)
				{
					MessageBox::Show(
						"Please select a user first.",
						"Warning",
						MessageBoxButtons::OK,
						MessageBoxIcon::Warning
					);

					return;
				}

				// Check that a role is selected
				if (cmbRole->SelectedItem == nullptr)
				{
					MessageBox::Show(
						"Please select a role.",
						"Warning",
						MessageBoxButtons::OK,
						MessageBoxIcon::Warning
					);

					return;
				}

				// Get selected user's ID
				int userId = Convert::ToInt32(
					dgvUsers->SelectedRows[0]->Cells["id"]->Value
				);

				String^ username =
					dgvUsers->SelectedRows[0]->Cells["username"]->Value->ToString();

				// Do not allow changing Admin role
				if (username == "admin")
				{
					MessageBox::Show(
						"The Admin account cannot be changed.",
						"Access Denied",
						MessageBoxButtons::OK,
						MessageBoxIcon::Warning
					);

					return;
				}

				String^ newRole =
					cmbRole->SelectedItem->ToString();

				String^ connString =
					"datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";

				MySqlConnection^ conn =
					gcnew MySqlConnection(connString);

				conn->Open();

				MySqlCommand^ cmd =
					gcnew MySqlCommand(
						"UPDATE users SET role=@role WHERE id=@id",
						conn
					);

				cmd->Parameters->AddWithValue("@role", newRole);
				cmd->Parameters->AddWithValue("@id", userId);

				cmd->ExecuteNonQuery();

				conn->Close();

				MessageBox::Show(
					"User role updated successfully!",
					"Success",
					MessageBoxButtons::OK,
					MessageBoxIcon::Information
				);

				// Reload users
				LoadUsers();

				// Clear selection
				cmbRole->SelectedIndex = -1;
			}
			catch (Exception^ ex)
			{
				MessageBox::Show(
					"Error updating role: " + ex->Message,
					"Database Error",
					MessageBoxButtons::OK,
					MessageBoxIcon::Error
				);
			}
		}
	};
}
