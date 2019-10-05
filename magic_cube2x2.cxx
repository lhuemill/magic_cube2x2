// ./magic_cube2x2.cxx
//
// Library of Magic Cube 2x2 (2 by 2) routines.
//
// Copyright 2019 Louis Huemiller
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//    http://www.apache.org/licenses/LICENSE-2.0
//
//    Unless required by applicable law or agreed to in writing, software
//    distributed under the License is distributed on an "AS IS" BASIS,
//    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//    See the License for the specific language governing permissions and
//    limitations under the License.
//

#include <cstring>
#include <iostream>
#include <string>
#include <sstream>

#include "magic_cube2x2.h"

using namespace std;

const vector<char> MagicCube2x2::faces = {
 'L', // Left
 'R', // Right
 'U', // Up
 'D', // Down
 'F', // Front
 'B', // Back
};

const vector<char> MagicCube2x2::colors = {
	'G', // Green
	'B', // Blue
	'Y', // Yellow
	'W', // White
	'O', // Orange
	'R', // Red
};

const std::string MagicCube2x2::solved = "BBBB-GGGG-YYYY-WWWW-RRRR-OOOO";

MagicCube2x2::MagicCube2x2(const string pos)
{
	if (pos.size() != sizeof(PosStr)) {
		throw invalid_argument(string("MagicCube2x2::") + __FUNCTION__
			+ " Unexpected pos lenght of: "
			+ to_string(pos.size())
			+ "\n  Expected: " + to_string(sizeof(PosStr)));
	}

	memcpy(&this->state, pos.c_str(), sizeof(this->state));

	return;
}

void MagicCube2x2::rotate(char face)
{
	PosStr orig;
	memcpy(&orig, &this->state, sizeof(orig));

	switch (face) {
	case 'L':
    this->state.lub = orig.ldb;
    this->state.luf = orig.lub;
    this->state.ldb = orig.ldf;
    this->state.ldf = orig.luf;
    this->state.ubl = orig.bdl;
    this->state.ufl = orig.bul;
    this->state.dbl = orig.fdl;
    this->state.dfl = orig.ful;
    this->state.ful = orig.ubl;
    this->state.fdl = orig.ufl;
    this->state.bul = orig.dbl;
    this->state.bdl = orig.dfl;
		break;
	case 'R':
		this->state.rub = orig.ruf;
		this->state.ruf = orig.rdf;
		this->state.rdb = orig.rub;
		this->state.rdf = orig.rdb;
		this->state.ubr = orig.fur;
		this->state.ufr = orig.fdr;
		this->state.dbr = orig.bur;
		this->state.dfr = orig.bdr;
		this->state.fur = orig.dfr;
		this->state.fdr = orig.dbr;
		this->state.bur = orig.ufr;
		this->state.bdr = orig.ubr;
		break;
	case 'U':
		this->state.ubl = orig.ufl;
		this->state.ubr = orig.ubl;
		this->state.ufl = orig.ufr;
		this->state.ufr = orig.ubr;
		this->state.lub = orig.ful;
		this->state.luf = orig.fur;
		this->state.rub = orig.bul;
		this->state.ruf = orig.bur;
		this->state.ful = orig.ruf;
		this->state.fur = orig.rub;
		this->state.bul = orig.luf;
		this->state.bur = orig.lub;
		break;
	case 'D':
		this->state.dbl = orig.dbr;
		this->state.dbr = orig.dfr;
		this->state.dfl = orig.dbl;
		this->state.dfr = orig.dfl;
		this->state.ldb = orig.bdr;
		this->state.ldf = orig.bdl;
		this->state.rdb = orig.fdr;
		this->state.rdf = orig.fdl;
		this->state.fdl = orig.ldb;
		this->state.fdr = orig.ldf;
		this->state.bdl = orig.rdb;
		this->state.bdr = orig.rdf;
		break;
	case 'F':
		this->state.ful = orig.fdl;
		this->state.fur = orig.ful;
		this->state.fdl = orig.fdr;
		this->state.fdr = orig.fur;
		this->state.luf = orig.dfl;
		this->state.ldf = orig.dfr;
		this->state.ruf = orig.ufl;
		this->state.rdf = orig.ufr;
		this->state.ufl = orig.ldf;
		this->state.ufr = orig.luf;
		this->state.dfl = orig.rdf;
		this->state.dfr = orig.ruf;
		break;
	case 'B':
		this->state.bul = orig.bur;
		this->state.bur = orig.bdr;
		this->state.bdl = orig.bul;
		this->state.bdr = orig.bdl;
		this->state.lub = orig.ubr;
		this->state.ldb = orig.ubl;
		this->state.rub = orig.dbr;
		this->state.rdb = orig.dbl;
		this->state.ubl = orig.rub;
		this->state.ubr = orig.rdb;
		this->state.dbl = orig.lub;
		this->state.dbr = orig.ldb;
		break;
	default:
		throw invalid_argument(string("MagicCube2x2::") + __FUNCTION__
			+ " Unexpected face value of: " + face);
	}

	return;
}

string MagicCube2x2::str(void)
{
	return string((char *) &this->state, sizeof(this->state));
}

string MagicCube2x2::displayStr(void)
{
	ostringstream result;

	result << "  " << this->state.ubl << this->state.ubr << endl;
	result << "  " << this->state.ufl << this->state.ufr << endl;

	result << this->state.lub << this->state.luf
		<< this->state.ful << this->state.fur
		<< this->state.ruf << this->state.rub
		<< this->state.bur << this->state.bul << endl;
	result << this->state.ldb << this->state.ldf
		<< this->state.fdl << this->state.fdr
		<< this->state.rdf << this->state.rdb
		<< this->state.bdr << this->state.bdl << endl;

	result << "  " << this->state.dfl << this->state.dfr << endl;
	result << "  " << this->state.dbl << this->state.dbr;

	return result.str();
}
