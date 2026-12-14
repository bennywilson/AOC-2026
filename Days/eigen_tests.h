
#include "Common.h"
#include "Eigen/Dense"
#include <iomanip>

void add_landmark(string& landmark, map<string, int64_t>& landmark_indices)
{
	if (!landmark_indices.contains(landmark))
	{
		landmark_indices[landmark] = (int64_t)landmark_indices.size();
	}
}

typedef map<string, double> ConstraintRow;
typedef pair<int, int> IntPair;

class LinearSystem
{
public:

	void add_landmark(const string& landmark)
	{
		if (!landmark_indices.contains(landmark))
		{
			landmark_indices[landmark] = (int64_t)landmark_indices.size();
		}
	}

	void load_constraints(const char* file_name)
	{
		typedef map<string, double> ConstraintRow;		// Rename to row
	//	map<string, int64_t> landmark_columns;

		vector<ConstraintRow> constraint_rows;

		LinearSystem linear_system;

		
		string input_buf;
		load_inputs_flat(string(file_name), 0, input_buf);
		istringstream input_stream(input_buf);
		string constraint_str;
		while (getline(input_stream, constraint_str))
		{
			const string name = constraint_str.substr(0, constraint_str.find(' '));
			assert(is_caps(name));
			add_landmark(name);

			ConstraintRow row;
			row[name] = 1;

			if (constraint_str.find(" is at ") != string::npos)
			{
				const IntPair nums = extract_numbers(constraint_str);
				rhs_values.push_back(nums);

				cout << name << " - at " << rhs_values[rhs_values.size() - 1].first << ", " << rhs_values[rhs_values.size() - 1].second << endl;

			}
			else if (constraint_str.find(" from ") != string::npos)
			{
				const size_t dependency_offset = constraint_str.find(" from ") + 6;
				const string dependency = constraint_str.substr(dependency_offset);
				add_landmark(dependency);
				row[dependency] = -1;

				const IntPair nums = extract_numbers(constraint_str);
				rhs_values.push_back(nums);

				cout << name << " - is " << rhs_values[rhs_values.size() - 1].first << ", " << rhs_values[rhs_values.size() - 1].second << " from " << dependency << endl;
			}
			else if (constraint_str.find(" between ") != string::npos)
			{
				const size_t between_offset = constraint_str.find(" between ");
				const string between_expr = constraint_str.substr(between_offset + 9);
				const std::string delimiter = " and ";

				const size_t pos = between_expr.find(delimiter);

				if (pos != std::string::npos) {
					const string dependency1 = between_expr.substr(0, pos);
					add_landmark(dependency1);
					row[dependency1] = -0.5;

					const string dependency2 = between_expr.substr(pos + delimiter.length());
					add_landmark(dependency2);
					row[dependency2] = -0.5;

					rhs_values.push_back(IntPair{ 0, 0 });

					cout << name << " - is between " << dependency1 << " and " << dependency2 << endl;
				}
			}

			constraint_rows.push_back(row);
		}

		// Add rhs
		const string x_pos_landmark("x_pos");
		const string y_pos_landmark("y_pos");
		add_landmark(x_pos_landmark);
		add_landmark(y_pos_landmark);

		// Build header
		const size_t num_landmarks = landmark_indices.size();
		const size_t num_constraints = constraint_rows.size();
		constraint_header.resize(num_landmarks);
		for (const auto& c : landmark_indices)
		{
			constraint_header[c.second] = c.first;
		}

		// Build matrix

		const size_t x_pos_idx = landmark_indices[x_pos_landmark];
		const size_t y_pos_idx = landmark_indices[y_pos_landmark];

		constraints_matrix.resize(num_constraints, vector<double>(num_landmarks, 0));
		for (int constraint_idx = 0; constraint_idx < constraint_rows.size(); constraint_idx++)
		{
			const auto& c = constraint_rows[constraint_idx];
			for (const auto& l : c)
			{
				const size_t landmark_idx = landmark_indices[l.first];
				constraints_matrix[constraint_idx][landmark_idx] = l.second;
			}
			constraints_matrix[constraint_idx][x_pos_idx] = rhs_values[constraint_idx].first;
			constraints_matrix[constraint_idx][y_pos_idx] = rhs_values[constraint_idx].second;

		}


		debug_print();
	}

	IntPair extract_numbers(const string& constraint_str)
	{
		regex num_regex(R"(-?\d+(\.\d+)?)");
		sregex_iterator cur_match(constraint_str.begin(), constraint_str.end(), num_regex);
		sregex_iterator last_match;

		static vector<int> nums;
		nums.clear();

		IntPair ret;
		int count = 0;
		while (cur_match != last_match)
		{
			nums.push_back(std::stoi(cur_match->str()));
			cur_match++;
			count++;
		}
		assert(count == 2);

		return IntPair{ nums[0], nums[1]};
	}

	void swap_rows(const int r1, const int r2)
	{
		assert(r1 != r2);

		vector<double> swap = move(constraints_matrix[r1]);
		constraints_matrix[r1] = move(constraints_matrix[r2]);
		constraints_matrix[r2] = move(swap);

		IntPair swap_rhs = rhs_values[r1];
		rhs_values[r1] = rhs_values[r2];
		rhs_values[r2] = swap_rhs;
	}

	void multiply_row(const int r, const double factor)
	{
		for (int i = 0; i < landmark_indices.size(); i++)
		{
			constraints_matrix[r][i] *= factor;
		}
	}

	void add_scalar_multiple(const int r1, const double scalar, const int r2)
	{
		for (int i = 0; i < landmark_indices.size(); i++)
		{
			constraints_matrix[r2][i] += constraints_matrix[r1][i] * scalar;
		}

	}

	void solve()
	{
		debug_print();

		// Move all zero rows to the bottom
		for (int r = 0; r < constraints_matrix.size(); r++)
		{
			bool is_row_zero = true;
			for (const auto c : constraints_matrix[r])
			{
				if (c != 0.)
				{
					is_row_zero = false;
					break;
				}
			}

			if (is_row_zero)
			{
				vector<double> swap = move(constraints_matrix[r]);
				constraints_matrix.erase(constraints_matrix.begin() + r);
				constraints_matrix.emplace_back();
				constraints_matrix.back() = swap;
			}
		}

		// Sort by left-most magnitude
		std::sort(constraints_matrix.begin(), constraints_matrix.end(), [](const vector<double>& a, const vector<double>& b) {
			assert(a.size() == b.size());
			for (int i = 0; i < a.size() - 2; i++)
			{
				const double abs_a = abs(a[i]);
				const double abs_b = abs(b[i]);
				if (abs_a == abs_b)
				{
					continue;
				}

				return abs_a > abs_b;
			}
			return a > b; // true means 'a' comes before 'b'
		});

		cout << "Sort matrix ====================================================\n";
		debug_print();

		// Eliminate
		for (int r = 0; r < constraints_matrix.size(); r++)
		{
			size_t leading = 0;
			auto& row = constraints_matrix[r]; 
			while (leading < row.size())
			{
				if (row[leading] != 0)
				{
					break;
				}
				leading++;
			}

			if (leading >= row.size())
			{
				// Hit a row of all zeroes so we're done
				break;
			}

			// Leading entry is 1
			multiply_row(r, 1. / row[leading]);


			//  *	Output = 11864,12266
			for (int i = 0; i < constraints_matrix.size(); i++)
			{
				if (i == r)
				{
					continue;
				}

				const double factor = -constraints_matrix[i][leading] / row[leading];
				add_scalar_multiple(r, -constraints_matrix[i][leading], i);
			}

		}
		cout << "Eliminate ====================================================\n";
		debug_print();

		const size_t shovel_idx = landmark_indices["SHOVEL"];
		const size_t x_idx = landmark_indices["X"];

		for (int i = 0; i < constraints_matrix.size(); i++)
		{
			if (constraints_matrix[i][shovel_idx] != 0)
			{
				cout << "Shovel at " << constraints_matrix[i][landmark_indices.size() - 2] << ", " << constraints_matrix[i][landmark_indices.size() - 1] << endl;
			}

			if (constraints_matrix[i][x_idx] != 0)
			{
				cout << "Shovel at " << constraints_matrix[i][landmark_indices.size() - 2] << ", " << constraints_matrix[i][landmark_indices.size() - 1] << endl;
			}

		}
	}

	void debug_print()
	{
		if (1)
		{
			return;
		}
		cout << "Print Matrix ========================\n";
		for (const auto& header : constraint_header)
		{
			cout << setw(15) << header;
		}

		cout << endl;
		for (const auto& r : constraints_matrix)
		{
			for (const auto& c : r)
			{
				if (isfinite(c) && std::trunc(c) == c)
				{
					cout << setw(15) << (int64_t)c;
				}
				else
				{
					cout << setw(15) << c;
				}
			}

			cout << "\n";
		}

		cout << "\n\n";
	}

	vector<string> constraint_header;

	vector<vector<double>> constraints_matrix;
	vector<IntPair> rhs_values;

	map<string, int64_t> landmark_indices;
};

static void verify_7_2()
{
	cout << "\nVerify 7 2 2 =================\n\n";

	if (1)
	{
		LinearSystem linear_system;
		linear_system.load_constraints("day7");
		linear_system.solve();
		/*string input_buf;
		load_inputs_flat("day7", 0, input_buf);

		string line;
		istringstream input_stream(input_buf);


		typedef map<string, double> ConstraintRow;		// Rename to row
		vector<ConstraintRow> constraint_row;
		vector<Vec2> rhs_values;

		LinearSystem linear_system;

		while (getline(input_stream, line))
		{
			linear_system.add_constraint(line);
		}*/
	}
	if (0)
	{
		string input_buf;
		load_inputs_flat("day7",0, input_buf);

		string line;
		istringstream input_stream(input_buf);



		vector<ConstraintRow> constraint_row;
		vector<Vec2> rhs_values;

		map<string, int64_t> landmark_columns;

		while (getline(input_stream, line))
		{
			Command new_command(line);

			ConstraintRow c;
			string landmark = new_command.name;
			c[landmark] = 1;

			add_landmark(landmark, landmark_columns);

			if (new_command.command_type == CommandType::At)
			{
				rhs_values.push_back(Vec2(new_command.position[0], new_command.position[1]));
			}
			else if (new_command.command_type == CommandType::Between)
			{
				c[new_command.dependencies[0]] = -0.5;
				c[new_command.dependencies[1]] = -0.5;

				add_landmark(new_command.dependencies[0], landmark_columns);
				add_landmark(new_command.dependencies[1], landmark_columns);
				rhs_values.push_back(Vec2(0, 0));
			}
			else if (new_command.command_type == CommandType::From)
			{
				c[new_command.dependencies[0]] = -1;

				add_landmark(new_command.dependencies[0], landmark_columns);
				rhs_values.push_back(Vec2(new_command.delta[0], new_command.delta[1]));

			}
			
			constraint_row.push_back(c);

		}

		assert(rhs_values.size() == constraint_row.size());

		Eigen::MatrixXd constraint_matrix(rhs_values.size(), landmark_columns.size());
		Eigen::MatrixXd right_hand_side(rhs_values.size(), 2);

		constraint_matrix.setZero();
		right_hand_side.setZero();

		for (int64_t i = 0; i < (int64_t)constraint_row.size(); ++i)
		{
			ConstraintRow& row = constraint_row[i];
			for (auto landmark : row)
			{
				int64_t landmark_idx = landmark_columns[landmark.first];
				constraint_matrix(i, landmark_idx) = landmark.second;

			}

			Vec2& point = rhs_values[i];
			right_hand_side(i, 0) = (double)point.x;
			right_hand_side(i, 1) = (double)point.y;
		}


		Eigen::MatrixXd solved = constraint_matrix.colPivHouseholderQr().solve(right_hand_side);

		for (auto l : landmark_columns)
		{
			std::cout << l.first << " = (" << solved(l.second, 0) << ", " << solved(l.second, 1) << ")\n";

			if (l.first == "X")
			{
				static int breakhere = 0;
				breakhere++;
			}
		}

		std::cout << "Residual: " << (constraint_matrix * solved - right_hand_side).norm() << "\n";
	}
	if (0)
	{
		Eigen::MatrixXd constraint_matrix(8, 9);
		Eigen::MatrixXd right_hand_side(8, 2);	// (x, y) per constraint

		//	A		B		C		D		E		F		G		H		SHOVEL
		constraint_matrix << 
			1,		0,		0,		0,		0,		0,		0,		0,		0,			// A is at 10606, 13707.
			-1,		1,		0,		0,		0,		0,		0,		0,		0,							// B is + 17, -161 from A
			0,		0,		1,		-1,		0,		0,		0,		0,		0,							// C is - 91, +60 from D
			0,		0,		0,		0,		1,		0,		0,		0,		0,							// E is at 10379, 13888
			0,		0,		0,		0,		0,		0,		1,		-1,		0,							// G is + 0, -0 from H	g = 14, 15 from 
			0,		0,		-0.5,	0,		0,		-0.5,	0.,		0.,		1,					// SHOVEL is between F and C
			0,		0,		0,		0,		0,		1,		0,		0,		0,							// F is at 9960, 13817
			0,		-0.5,	0,		1,		-0.5,	0,		0,		0,		0;					// D is between E and B*/

		right_hand_side << 10606, 13707,
			17, -161,
			-91, 60,
			10379, 13888,
			0, 0,
			0, 0,
			9960, 13817,
			0, 0;

		cout << "Day 7 Part 1" << endl;



		Eigen::MatrixXd solved = constraint_matrix.colPivHouseholderQr().solve(right_hand_side);

		const char* names[] = { "A", "B", "C", "D", "E", "F", "G", "H", "SHOVEL" };
		for (int i = 0; i < 9; ++i)
			std::cout << names[i] << " = (" << solved(i, 0) << ", " << solved(i, 1) << ")\n";

		std::cout << "Residual: " << (constraint_matrix * solved - right_hand_side).norm() << "\n";
	}
}


/**
*	(13, 4, 1) * [a   b ] = (47, 30)
*				 [c   d ]
*				 [tx  ty]
*
*   (31, 33, 1) * [a   b ] = (29, 59)
*				  [c   d ]
*				  [tx  ty]
*
*	(4, 9, 1) * [a   b ] = (46,35)
*				[c   d ]
*				[tx  ty]
*
* matrix =	[-1	 0]
*			[0	 1]
*			[60	26]
*
*/
static void verify_6_2()
{
	cout << "----- Day 6 - 2: Verification -----" << endl;
	// Day 6 - Part 2 verification
	Eigen::MatrixXd X(3, 3);
	X << 13, 31, 4,
		4, 33, 9,
		1, 1, 1;

	Eigen::MatrixXd Y(2, 3);
	Y << 47, 29, 56,
		30, 59, 35;

	Eigen::MatrixXd A = X.transpose()
		.colPivHouseholderQr()
		.solve(Y.transpose())
		.transpose();

	std::cout << "Found Matrix A:\n" << A << std::endl;
	std::cout << "\nVerification (A * X):\n\n" << A * X << std::endl;
}

static void eigen_test()
{
	cout << "eigen_test ------------------------------------" << endl;

	verify_7_2();
}
