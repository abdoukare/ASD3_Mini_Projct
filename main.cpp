#include <iostream>
#include "PatientBST.h"
#include "Consultation.h"
#include "Stack.h"
#include "Queue.h"
#include "main.h"

using namespace std;

// ---------- Helper function (ONLY formatting) ----------
void PrintLine(char c = '=', int length = 40) {
	for (int i = 0; i < length; i++)
		cout << c;
	cout << endl;
}

int main() {

	PrintLine();
	cout << "PATIENT MANAGEMENT SYSTEM" << endl;
	PrintLine();

	PatientNode* root = nullptr;

	// ---------- Insert patients (UNCHANGED DATA) ----------
	Patient p1;
	p1.ID = 001;
	p1.age = 45;
	p1.Fname = "Abdelkhalek";
	p1.Lname = "Kadjoudj";
	p1.consultations = nullptr;
	root = InsertPatient(root, p1);

	Patient p2;
	p2.ID = 002;
	p2.age = 30;
	p2.Fname = "Sara";
	p2.Lname = "Ahmed";
	p2.consultations = nullptr;
	root = InsertPatient(root, p2);

	Patient p3;
	p3.ID = 003;
	p3.age = 25;
	p3.Fname = "Lina";
	p3.Lname = "Mohamed";
	p3.consultations = nullptr;
	root = InsertPatient(root, p3);

	// ---------- Search patient ----------
	int searchID = 005;
	PatientNode* foundPatient = SearchPatient(root, searchID);

	PrintLine('-');
	if (foundPatient != nullptr) {
		cout << "Patient found: "
			<< foundPatient->data.Fname << " "
			<< foundPatient->data.Lname
			<< ", Age: " << foundPatient->data.age
        << "Medical record: " 
        << foundPatient->data.consultations->data.consultationDate.day << "/"
        << foundPatient->data.consultations->data.consultationDate.month << "/"
        << foundPatient->data.consultations->data.consultationDate.year << " "
			<< "Medical record:" << foundPatient->data.consultations->data.attendingPhysician
			<< "Medical record:" << foundPatient->data.consultations->data.diagnosis << endl;

	}
	else {
		cout << "Patient with ID " << searchID << " not found." << endl;
	}

	// ---------- Delete patient ----------
	root = DeletePatient(root, 002);
	foundPatient = SearchPatient(root, searchID);

	if (foundPatient != nullptr) {
		cout << "Patient found: "
			<< foundPatient->data.Fname << " "
			<< foundPatient->data.Lname
			<< ", Age: " << foundPatient->data.age << endl;
	}
	else {
		cout << "Patient with ID " << searchID << " deleted." << endl;
	}

	// ---------- Add consultations (UNCHANGED DATA) ----------
	Consultation c1;
	c1.consultationDate = { 15, 6, 2024 };
	c1.diagnosis = "diabeties";
	c1.attendingPhysician = "Dr. Amira boudaoudi";
	AddConsultation(root, 001, c1);

	Consultation c2;
	c2.consultationDate = { 20, 6, 2024 };
	c2.diagnosis = "cardiac";
	c2.attendingPhysician = "Dr. Monsef boudaoudi";
	AddConsultation(root, 003, c2);

	// ---------- Display last consultations ----------
	PrintLine('-');
	DisplayLastConsultation(root, 001);
	DisplayLastConsultation(root, 003);

	// ---------- Statistics ----------
	PrintLine('=');
	DisplayStatistics(root);

	// ---------- Inactive patients ----------
	PrintLine('=');
	int duration = 2; // months
	root = RemoveInactivePatients(root, duration);
	return 0;
}
