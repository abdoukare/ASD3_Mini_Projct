#pragma once
#include "Consultation.h"
#include <iostream>
using namespace std;

// Enqueue a consultation to the queue (add to tail)
void EnqueueConsultation(ConsultationNode*& front, ConsultationNode*& tail, Consultation c) {
    ConsultationNode* newNode = new ConsultationNode();
    newNode->data = c;
    newNode->next = nullptr;
    if (tail == nullptr) {
        // empty queue
        front = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

// Dequeue a consultation from the queue (remove from head)
Consultation DequeueConsultation(ConsultationNode*& front, ConsultationNode*& tail) {
    if (front == nullptr) {
        throw runtime_error("Queue is empty. Cannot dequeue.");
    }
    ConsultationNode* temp = front;
    Consultation data = temp->data;
    front = front->next;
    if (front == nullptr) {
        // queue became empty
        tail = nullptr;
    }
    delete temp;
    return data;
}
