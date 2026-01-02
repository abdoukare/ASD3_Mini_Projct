#pragma once
#include <string>

// Forward declaration to avoid circular include with Consultation.h
struct ConsultationNode;

using namespace std;

/*
this file contains the Patient structure that contains:
the patient's last and first name and age ,
the patient's ID ,

*/

struct Patient {
	int ID;
	int age;
	string Fname;
	string Lname;
	ConsultationNode* consultations; // head of the linked list of consultations

};
// the definition of PatientNode for the BST

struct PatientNode { // the tree 
	Patient data;
	PatientNode* left;
	PatientNode* right;
};
// function to create a new patient node
PatientNode* CreatePatientNode(Patient p) {
	PatientNode* newNode = new PatientNode();
	newNode->data = p;        // copy provided patient data
	newNode->left = nullptr;
	newNode->right = nullptr;
	return newNode;
}
// InsertPatient function that inserts a new patient into the bst 

PatientNode* InsertPatient(PatientNode* root, Patient p) {
	if (root == nullptr) {
		return CreatePatientNode(p);
	}
	if (p.ID < root->data.ID) {
		root->left = InsertPatient(root->left, p);
	}
	else
		if (p.ID > root->data.ID) {
			root->right = InsertPatient(root->right, p);
		}
	return root;
}

// function to search for a patient by ID
PatientNode* SearchPatient(PatientNode* root, int id) {
	if (root == nullptr || root->data.ID == id) {
		return root;
	}
	else
		if (id < root->data.ID) {
			return SearchPatient(root->left, id);
			
		}
		else
			if (id > root->data.ID) {
				return SearchPatient(root->right, id);
			}
}
// a helper function to find the minimum value node in a given tree

PatientNode* FindMin(PatientNode* node) {
	PatientNode* current = node;
	// loop down to find the leftmost leaf
	while (current && current->left != nullptr) {
		current = current->left;
	}
	return current;
}


// a function to delete a patient from bst 
PatientNode* DeletePatient(PatientNode* root, int id) {
	if (root == nullptr) {
		return root;
	}
	// If the data to be deleted is smaller than the root's
	// data then it lies in the left subtree
	if (id < root->data.ID) {
		root->left = DeletePatient(root->left, id);
	}
	// if the data to be deleted is greater than the roots data then it lies in right subtree
	else 
		if (id > root->data.ID) {
		root->right = DeletePatient(root->right, id);
	}
	// if data is same as root's data, then This is the node
	// to be deleted
	else {
		// node with only one child or no child
		if (root->left == nullptr) {
			PatientNode* temp = root->right;
			delete root;
			return temp;
		}
		else
			if (root->right == nullptr) {
				PatientNode* temp = root->left;
				delete root;
				return temp;
			}
		// node with two children: Get the inorder successor (smallest in the right subtree)
		// we will use a helper function that finds the minimum value node in a given tree
		PatientNode* temp = FindMin(root->right);
		// Copy the inorder successor's content to this node
		root->data = temp->data;
		// Delete the inorder successor
		root->right = DeletePatient(root->right, temp->data.ID);
	}
	return root;
}