// node.cpp
#include "Node.h"

// Default‐Konstruktor: setzt Felder auf sinnvolle Startwerte
Node::Node()
	: key(0)
	, val(0)
	, left(nullptr)
	, right(nullptr)
	, N(0)
	, color(BLACK)
{
}

// Vollwertiger Konstruktor
Node::Node(int key, int val, int N, bool color)
	: key(key)
	, val(val)
	, left(nullptr)
	, right(nullptr)
	, N(N)
	, color(color)
{
}
