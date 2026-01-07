#pragma once
#include "Consultation.h"
#include <iostream>
using namespace std;

// Push a consultation onto the stack (add to head)
void PushConsultation(ConsultationNode*& stack, Consultation c) {
    //  Create new node
    ConsultationNode* newNode = new ConsultationNode();
	// make the node points to the current stack top
	newNode->data = c;
	// update stack top to new node
	newNode->next = stack;
	// set the new node as the head of the stack
	stack = newNode;
}

// Pop a consultation from the stack (remove from head)
Consultation PopConsultation(ConsultationNode*& stack) {
    //  Check if stack is empty 
    if(stack == nullptr) {
        throw runtime_error("Stack is empty. Cannot pop.");
	}
	// save top node data
	ConsultationNode* topNode = stack;
	Consultation data = topNode->data;
	// remove top node from stack
	stack = stack->next;
	delete topNode;
	return data;
}