#include "vertex.h"
using namespace std;

int vertex::count = 0;

//Default Constructor when label is not known
vertex::vertex() : ver("")
{
	count++;
}

//Parameterised Constructor when label is known
vertex::vertex(const string& ver) : ver(ver)
{
	count++;
}

//Copy constructor: a new object exists, so count must go up
vertex::vertex(const vertex& other) : ver(other.ver)
{
	count++;
}

//Copy assignment: no new object is created, so count does not change
vertex& vertex::operator=(const vertex& other)
{
	ver = other.ver;
	return *this;
}

vertex::~vertex(){
	count--;
}

//Fns to return label, count
string vertex::get_label() const{
	return ver;
}


istream& operator>>(istream& is, vertex& vtx){
    is >> vtx.ver;
    return is;
}

int vertex::get_count(){
	return count;
}

ostream& operator<<(ostream& os, const vertex& vtx){
    os << vtx.ver;
    return os;
}
//Overloading of == operator
bool vertex::operator==(const vertex& other) const {
    return ver == other.ver;
}
