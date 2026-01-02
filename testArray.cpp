// File: ArrayDebug.cpp
// Driver for Array ADT. 
// Debugging Demo

/************************************************************/
/* Author:         Alexander Lowe - original provided by    */
/*                 Dr. Spiegel                              */
/* Major:          Computer Science                         */
/* Creation Date:  April 2, 2024                            */
/* Due Date:       April 3, 2024                            */
/* Course:         CSC136 030                               */
/* Professor Name: Dr. Spiegel                              */
/* Assignment:     #3                                       */
/* Filename:       testArray.cpp                            */
/* Purpose:        Test file existing to help debug and     */
/*                 demonstrate the functionality of         */
/*                 the template class in Array.h            */
/*                                                          */
/************************************************************/

//Boiler Plate
#include <iostream>
#include <fstream>
#include "Array.h"

int main()
{ 
  //Declaring
  //Two Array object w/ constructor 1
  Array<int> one(2);
  Array<int> alpha(4, 6, 2);
  //Array object w/ constructor 2
  Array<char> two(4, 'g', 3);
  //declare a little a array
  double arr[3] = {3.2, 6.8, 2.3};
  // declare Big A Array
  Array<double> three(arr, 6, 5, 3);
  //ifstream variables/Array
  ifstream inputFile("istream.txt");
  Array<int> six(1);

  //Testing
  //Test array 1 and subscript overload
  cout << "one[1] BEFORE subscript assignment: "<< one[1] << endl;
  one[1]=23;
  cout << "one[1]=23;" << endl;
  cout << "one[1] AFTER subscript assignment: "<< one[1] << endl << endl;

  //Test array 2 and addition assignment (partial)
  cout << "two[] BEFORE addition assignment (partially full): "<< two << endl;
  two+='f';
  cout << "two+='f';" << endl;
  cout << "two[] AFTER addition assignment (partially full): "<< two << endl << endl;
  //Test array 2 and addition assignment (full)
  cout << "two[] BEFORE addition assignment (full): "<< two << endl;
  two+=20;
  cout << "two+=20;" << endl;
  cout << "two[] AFTER addition assignment (full): "<< two << endl << endl;

  //Test array 1 and copy constructor
  cout << "one[], used to create four[] : "<< one << endl;
  Array<int> four(one);
  cout << "Array<int> four(one);" << endl;
  cout << "four[], created with copy constructor: "<< four << endl << endl;

  //Test array 1 and assignment operator
  cout << "one[] and alpha[] BEFORE assignment: "<< one << ", " << alpha << endl;
  one=alpha;
  cout << "one=alpha;" << endl;
  cout << "one[] AFTER assignment: "<< one << endl << endl;

  //Test array 1 and subscript assignment
  cout << "one[] BEFORE subscript assignment: "<< one << endl;
  one[0]=46;
  cout << "one[0]=46;" << endl;
  cout << "one[] AFTER subscript assignment: "<< one << endl << endl;

  //Array 3 and Inspector functions
  cout<<"three[]: " << three << endl;
  cout<< "three.getCapacity(): " << three.getCapacity() << " getNumElts(three): " << three.getNumElts() << endl << endl;

  //Read in file
  inputFile >> six;
  cout << "inputFile >> six;" << endl <<"six[]: "<< six << endl;
  
 return(0);
}