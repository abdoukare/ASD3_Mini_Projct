#pragma once
#include <iostream>
#include <string>
#include "PatientBST.h"
#include <ctime> // we need this for answering the task 10
using namespace std;

/*

 creating the consultaion structure that contains :
 consultation date thats gonna be a struct too  , 
 the diagnosis , 
 the attending physicain's name
 that consultaion struct will be represented as a linkedlist 
 */
struct Date {
	int day;
	int month;
	int year;
};

struct Consultation {
	Date consultationDate;
	string diagnosis;
	string attendingPhysician;
};
// the linked list node for the consultation

struct ConsultationNode {
	Consultation data;
	ConsultationNode* next;
};

// helper function to get the current date
void GetCurrentDate(int& day, int& month, int& year) {
	time_t now = time(0);
	tm currentDate;
	localtime_s(&currentDate, &now);
	day = currentDate.tm_mday;
	month = currentDate.tm_mon + 1;
	year = currentDate.tm_year + 1900;
}
int duration = 2; // duration in months for inactivity
// Create the function to add a consultation to a patient's consultation linked list
void AddConsultation(PatientNode* root, int patientId, Consultation c) {
	// Search for the patient in the BST
	PatientNode* patientNode = SearchPatient(root, patientId);
	// If the patient is found, add the consultation to their linked list
	if (patientNode != nullptr){
		ConsultationNode* newNode = new ConsultationNode();
		newNode->data = c; 
		newNode->next = patientNode->data.consultations; 
		patientNode->data.consultations = newNode; // Update head to new node
		cout << "Consultation added for patient ID " << patientId << "." << endl;
	}
	else
	{
		cout << "Patient with ID " << patientId << " not found. Consultation not added." << endl;
	};
};

// Function to Display last consultation of a patient 
void DisplayLastConsultation(PatientNode* root, int patientId) {
	// search for the user
	PatientNode* patient = SearchPatient(root, patientId);
	// if found 
	if (patient != nullptr){
		// if the patient has consultations
		if (patient->data.consultations != nullptr) {
			// access the head of the list
			ConsultationNode* lastconsultaion = patient->data.consultations;
			// display the last consultation details
			cout << "Last Consultation for Patient ID " << patientId << " :" << endl;
			cout << "Date: " << lastconsultaion->data.consultationDate.day << "/" 
				<< lastconsultaion->data.consultationDate.month << "/" 
				<< lastconsultaion->data.consultationDate.year << endl;
			cout << "Diagnosis: " << lastconsultaion->data.diagnosis << endl;
			cout << "Attending Physician: " << lastconsultaion->data.attendingPhysician << endl;
		}
		else {
			cout << "No consultations found for patient ID " << patientId << "." << endl;
		}
	}
	else {
				cout << "Patient with ID " << patientId << " not found." << endl;

	}

}


// helper function to count consultations for one patient
int CountConsultations(ConsultationNode* cons) {
	int count = 0;
	while (cons != nullptr){
		count++;
		cons = cons->next;
	}
	return count;
}

// helper function to traverse the tree and collect statistics
void TraverseAndCollect(PatientNode* root, int& totalPatients, int& patientsOver65,
	int& maxConsultations, string& maxPatientName) {
	if (root == nullptr) {
		return;
	}
	// In-order traversal: left, root, right
	TraverseAndCollect(root->left, totalPatients, patientsOver65, maxConsultations, maxPatientName);
	// 2. Process CURRENT node
	totalPatients++;
	if (root->data.age > 65) {
		patientsOver65++;
	}
	int consultationCount = CountConsultations(root->data.consultations);
	if (consultationCount > maxConsultations) {
		maxConsultations = consultationCount;
		maxPatientName = root->data.Fname + " " + root->data.Lname;
	}
	// 3. Traverse RIGHT subtree
	TraverseAndCollect(root->right, totalPatients, patientsOver65, maxConsultations, maxPatientName);
}

/*
function to diplay the stats of and diplsaying these informations 
• the total number of registered patients,
• the number of patients aged over 65,
• the last name and first name of the patient who has the highest number of
consultations.
*/

void DisplayStatistics(PatientNode* root) {
	int totalPatients = 0;
	int patientsOver65 = 0;
	int maxConsultations = 0;
	string maxPatientName = "";

	// TODO: Traverse the tree and collect statistics using in-order traversal
	TraverseAndCollect(root, totalPatients, patientsOver65, maxConsultations, maxPatientName);

	// Display results
	cout << "\n========== STATISTICS ==========\n";
	cout << "Total patients: " << totalPatients << endl;
	cout << "Patients over 65: " << patientsOver65 << endl;
	cout << "Patient with most consultations: " << maxPatientName
		<< " (" << maxConsultations << " consultations)" << endl;
}
// helper function to calculate the difference in months 

int CalculateMonthsDifference(Date lastConsultation, int currentDay, int currentMonth, int currentYear) {
	// Calculate total months from year 0 for both dates
	int currentTotalMonths = currentYear * 12 + currentMonth;
	int lastConsultationTotalMonths = lastConsultation.year * 12 + lastConsultation.month;

	int monthsDiff = currentTotalMonths - lastConsultationTotalMonths;
	return monthsDiff;
}

// helper function to check if patient is inactive

bool IsPatientInactive(PatientNode* patient, int duration, int currentDay, int currentMonth, int currentYear) {
	// Check if patient has consultations
	if(patient->data.consultations == nullptr) {
		cout<< "the patient has no consultaions "<<endl;
		return true;
	}
	// Get last consultation (head of list)
	ConsultationNode* lastconsultaion = patient->data.consultations;
	Date lastDate = lastconsultaion->data.consultationDate;
	
	// Calculate months difference
	int monthsDiff = CalculateMonthsDifference(lastDate, currentDay, currentMonth, currentYear);
	// Return true if >= duration
	return monthsDiff >= duration;
}

// helper function to traverse the tree and collect inactive patient IDs
void CollectInactiveIDs(PatientNode* root, int duration, int currentDay, int currentMonth, int currentYear,
	int inactiveIDs[], int& count) {
	if (root == nullptr) {
		return;
	}
	// Travers left subtree
	CollectInactiveIDs(root->left, duration, currentDay, currentMonth, currentYear, inactiveIDs, count);
	// check if current patient is inactive 
	if (IsPatientInactive(root, duration, currentDay, currentMonth, currentYear)) {
		inactiveIDs[count++] = root->data.ID;
	}
	// Traverse right subtree
	CollectInactiveIDs(root->right, duration, currentDay, currentMonth, currentYear, inactiveIDs, count);
}

// Function to removeclients that are inactive for certain period 
PatientNode* RemoveInactivePatients(PatientNode* root, int duration) {
	// Get current date
	int currentDay, currentMonth, currentYear;
	GetCurrentDate(currentDay, currentMonth, currentYear);

	// Array to collect inactive patient IDs
	int inactiveIDs[100];
	int count = 0;

	// Pass 1: Find inactive patients
	CollectInactiveIDs(root, duration, currentDay, currentMonth, currentYear, inactiveIDs, count);

	// Pass 2: Delete them
	for (int i = 0; i < count; i++) {
		root = DeletePatient(root, inactiveIDs[i]);
		cout << "Removed inactive patient with ID: " << inactiveIDs[i] << endl;
	}

	if (count == 0) {
		cout << "No inactive patients found." << endl;
	}

	return root;
}