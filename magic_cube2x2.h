// ./magic_cube2x2.h
//
// Declaration of Magic Cube 2x2 (2 by 2) Library Interfaces.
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

#include <string>
#include <vector>

class MagicCube2x2 {
	public:
		static const std::vector<char> faces;
		static const std::vector<char> colors;

		struct PosStr {
			char lub; // Left  Upper Back
			char luf; // Left  Upper Front
			char ldb; // Left  Upper Back
			char ldf; // Left  Upper Front
			char dash1;
			char rub; // Right Upper Back
			char ruf; // Right Upper Front
			char rdb; // Right Down  Back
			char rdf; // Right Down  Front
			char dash2;
			char ubl; // Upper Back  Left
			char ubr; // Upper Back  Right
			char ufl; // Upper Front Left
			char ufr; // Upper Front Right
			char dash3;
			char dbl; // Down  Back  Left
			char dbr; // Down  Back  Right
			char dfl; // Down  Front Left
			char dfr; // Down  Front Right
			char dash4;
			char ful; // Front Upper Left
			char fur; // Front Upper Right
			char fdl; // Front Down  Left
			char fdr; // Front Down  Right
			char dash5;
			char bul; // Back  Upper Left
			char bur; // Back  Upper Right
			char bdl; // Back  Down  Left
			char bdr; // Back  Down  Right
		};

		// Solved condition of cube using standard coloring,
		// with colors of faces as follows:
		//   Left:  Blue
		//   Right: Green
		//   Up:    Yellow
		//   Down:  White
		//   Front: Red
		//   Back:  Orange
		static const std::string solved;

		MagicCube2x2(const std::string pos);
		void rotate(char face);
		std::string str(void);
		std::string expr(void);
		std::string displayStr(void);

	private:
		PosStr state;
};
