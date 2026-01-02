// File: Array.h
// Template array class definition and implementation
// Written by Daniel Spiegel

/************************************************************/
/* Author:         Alexander Lowe - original provided by    */
/*                 Dr. Spiegel                              */
/* Major:          Computer Science                         */
/* Creation Date:  April 2, 2024                            */
/* Due Date:       April 3, 2024                            */
/* Course:         CSC136 030                               */
/* Professor Name: Dr. Spiegel                              */
/* Assignment:     #3                                       */
/* Filename:       Array.h                                  */
/* Purpose:        Updated template array class definition  */
/*                 and implementation. Added functionality  */
/*                 to handle partially filled arrays.       */
/*                                                          */
/************************************************************/

//Boiler Plate
#ifndef ARRAY_H
#define ARRAY_H

#include <iostream>
#include <assert.h>

using namespace std;

// Template array class declaration
template <typename eltType> class Array {
	public:
		// default constructor
		Array(int cap = 10);
		// constructor initializes elements to given value
		Array(int cap, const eltType &val, int inUse);
		// constructor initializes from a standard array
		Array(const eltType A[], int cap, int inUse, int arrSize);
		// copy constructor
		Array(const Array<eltType> &A);
		// destructor
		~Array();
		// append element to array
		Array<eltType> &operator+=(eltType);
		// inspector for size of the list
		int getCapacity() const { return capacity; }
		// assignment operator
		Array<eltType> &operator=(const Array<eltType> &A);
		// inspector for element of a constant list
		const eltType& operator[](int i) const;
		// inspector for element of a nonconstant list
		eltType& operator[](int i);

        // mutator function for capacity data member
        void setCapacity(int cap) { capacity = cap; }
        // mutator function for numElts data member
        void setNumElts(int inUse) { numElts = inUse; }
        // inspector function for size of the list
        int getNumElts() const { return numElts; }


	private:
		// data members
		eltType *elements;// pointer to list elements
		int capacity; // size of list

        int numElts; // number of elements in use in list
};

// default constructor
// Function: Constructor
// Description: Creates an object in the Array class using its one parameter
// which determines the capacity of the Array. Aborts program if either
// the assertion for a capacity greater than one or the existence of any
// elements in the array fail. Assigns numElts the value of the capacity.
// Parameters: int cap - IMPORT - Array capacity value
// Return Value: NONE
template <typename eltType> Array<eltType>::Array(int cap) {
	assert(cap > 0);
	capacity = cap;
	numElts = cap;
	elements = new eltType [cap];
	assert(elements);
}

// constructor initializes elements to given value
// Function: Constructor
// Description: Creates an object in the Array class using its three parameters
// which determine the capacity of the Array, the value to assign to elements 
// in use, and the number of elements in use.
// Assigns zero to any elements not in use within capacity.
// Aborts program if either the assertion for a capacity greater than
// one or the existence of any elements in the array fail. Assigns numElts
// the number of elements in use.
// Parameters: int cap - IMPORT - Array capacity value
//			   const eltType &val - IMPORT - value to assign elements in use
//             int inUse - IMPORT - number of elements in use
// Return Value: NONE
template <typename eltType>
Array<eltType>::Array(int cap, const eltType &val, int inUse) {
	assert(cap > 0);
	capacity = cap;
	numElts = inUse;
	elements = new eltType [cap];
	assert(elements);
	for (int index = 0; index < cap; ++index) {
		if(index < inUse){
			elements[index] = val;
		}
		else{
			elements[index] = 0;
		}
	}
}

// constructor initializes from a standard array
// Function: Constructor
// Description: Creates an object in the Array class using its four parameters
// which determine the standard array from which the new Array shall be
// populated, the capacity of the Array, the number of elements in use, and
// the size of the standard array used to populate the new Array.
// Assigns zero to any elements beyond those from the standard array.
// Aborts program if either the assertion for a capacity greater than
// one or the existence of any elements in the array fail. Assigns numElts
// the number of elements in use.
// Parameters: const eltType A[] - IMPORT - standard array to populate new Array with
//             int cap - IMPORT - Array capacity value
//             int inUse - IMPORT - number of elements in use
//             int arrSize - IMPORT - number of elements in the standard array A[]
// Return Value: NONE
template <typename eltType>
Array<eltType>::Array(const eltType A[], int cap, int inUse, int arrSize) {
	assert(cap > 0);
	capacity = cap;
	numElts = inUse;
	elements = new eltType [cap];
	assert(elements);
	for (int index = 0; index < cap; ++index) {
		if(index < arrSize){
			elements[index] = A[index];
		}
		else{
			elements[index] = 0;
		}
	}
}

// copy constructor
// Function: Copy Constructor
// Description: Creates an object in the Array class using another object
// of the template array class as a parameter. Makes a deep copy of
// the argument Array and assigns capacity and numElts to those values
// held by the argument Array.
// Assigns zero to any elements beyond those from the argument array.
// Aborts program if the assertion of the existence of any elements in
// the Array fails.
// Parameters: const Array<eltType> &A - IMPORT - an object in the template array class
// Return Value: NONE
template <typename eltType> Array<eltType>::Array(const Array<eltType> &A) {
	setCapacity(A.getCapacity());
    setNumElts(A.getNumElts());
	elements = new eltType [A.getCapacity()];
	assert(elements);
	for (int idx = 0; idx < A.getNumElts(); ++idx)
		if(idx < numElts){
			elements[idx] = A[idx];
		}
		else{
			elements[idx] = 0;
		}
}

// destructor
// Function: Destructor / Tilde ~ operator overload
// Description: Destroys argument to free up memory.
// Parameters: Array() - IMPORT - object in the template array class
// Return Value: NONE
template <typename eltType> Array<eltType>::~Array() {
	delete [] elements;
}

// Append element to array
// Function: Append element / Addition Assignment += operator overload
// Description: Adds given value to the end of an Array object as an element.
// Either occupies the soonest unused location, or redefines the capacity
// and numElts count of the Array object to make room for the new element.
// Parameters: eltType elt - IMPORT - pointer to list element
// Return Value: Array object
template <typename eltType> Array<eltType> &Array<eltType>::operator+=(eltType elt) {
	if(getCapacity() == getNumElts()){
		eltType *temp=new eltType[capacity+1];
		for (int i = 0; i < getCapacity(); ++i)
		temp[i]=elements[i];
		temp[capacity++]=elt;
		delete [] elements;
		elements=temp;
		setNumElts(getNumElts()+1);
		return(*this);
	}
	else{
		elements[getCapacity()-(getCapacity() - getNumElts())] = elt;
		setNumElts(getNumElts()+1);
		return(*this);
	}
}

// assignment
// Function: Assignment / Assignment = operator overload
// Description: Redefines the capacity, number of elements
// in use, and element values to be equivalent to another array's values.
// Parameters: const Array<eltType> &A - IMPORT - Array object
// Return Value: Array Object
template <typename eltType>
Array<eltType>& Array<eltType>::operator=(const Array<eltType> &A) {
	if (this != &A) {
		if (getCapacity() != A.getCapacity()) {
			delete [] elements;
			setCapacity(A.getCapacity());
			setNumElts(A.getNumElts());
			elements = new eltType [A.getCapacity()];
			assert(elements);
		}
		for (int i = 0; i < A.getCapacity(); ++i)
			elements[i] = A[i];
	}
	return *this;
}

// inspector of the value of an individual element
// Function: Subscript / Subscript [] operator overload
// Description: Checks that the index of the given Array object is not less
// than zero and that the requested index is less than the total 
// capacity of the array, then furnishes the value of the 
// element at the given index of the Array object.
// Parameters: int i - IMPORT - index of Array object
// Return Value: integer
template <typename eltType>
const eltType& Array<eltType>::operator[](int i) const {
	assert((i >= 0) && (i < getCapacity()));
	return elements[i];
}

// inspector/mutator facilitator of individual element
// Function: Subscript / Subscript [] operator overload
// Description: Checks that the index of the given Array object is not less
// than zero and that the requested index is less than the number of
// elements in use in the array, then either furnishes the value of the 
// element at the given index of the Array object or updates it as
// assigned.
// Parameters: int i - IMPORT - index of Array object
// Return Value: integer
template <typename eltType>
eltType& Array<eltType>::operator[](int i) {
	assert((i >= 0) && (i < getNumElts()));
	return elements[i];
}

// template insertion operator for Array
// Function: Output stream / Ostream << operator overload
// Description: Limits output stream of Array objects to those 
// elements that are in use and formats text appropriately.
// Parameters: ostream &sout - IMPORT - Ostream reference
//             const Array<eltType> - IMPORT - Array object
// Return Value: Ostream reference
template <typename eltType>
ostream& operator<<(ostream &sout, const Array<eltType> &A){
	sout << "[ ";
	for (int i = 0; i < A.getNumElts(); ++i)
		sout << A[i] << " ";
	sout << "]";
	return sout;
}

// insertion operator for Array<char>
// Function: Output stream / Ostream << operator overload
// Description: Iterates through Array objects of characters
// and outputs each element.
// Parameters: ostream &sout - IMPORT - Ostream reference
//             const Array<char> - IMPORT - Array object
// Return Value: Ostream reference
ostream& operator<<(ostream &sout,const Array<char> &A) {
	for (int i = 0; i < A.getCapacity(); ++i)
		sout << A[i];
	return sout;
}

// >> operator overload for reading in from a file
// Function: Input stream / Istream >> operator overload
// Description: Reads in values from a file and appends them to an
// Array object until the istream reaches the end of the input from the file.
// Parameters: istream &sin - IMPORT - input stream reference
//             Array<eltType> &A - IMPORT - Array object
// Return Value: Istream reference
template <typename eltType>
istream& operator>>(istream &sin, Array<eltType> &A){
	eltType value;
	while(sin >> value){
		A += value;
	}
	return sin;
}


#endif
