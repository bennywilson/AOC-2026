#include "Common.h"

#include "Eigen/Dense"

typedef map<string, double> ConstraintRow;
typedef pair<int64_t, int64_t> IntPair;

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
		typedef map<string, double> ConstraintRow;
		vector<ConstraintRow> constraint_rows;
		vector<IntPair> rhs_values;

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

				//cout << name << " - at " << rhs_values[rhs_values.size() - 1].first << ", " << rhs_values[rhs_values.size() - 1].second << endl;
			}
			else if (constraint_str.find(" from ") != string::npos)
			{
				const size_t dependency_offset = constraint_str.find(" from ") + 6;
				const string dependency = constraint_str.substr(dependency_offset);
				add_landmark(dependency);
				row[dependency] = -1;

				const IntPair nums = extract_numbers(constraint_str);
				rhs_values.push_back(nums);

				//cout << name << " - is " << rhs_values[rhs_values.size() - 1].first << ", " << rhs_values[rhs_values.size() - 1].second << " from " << dependency << endl;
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

					//cout << name << " - is between " << dependency1 << " and " << dependency2 << endl;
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
			constraints_matrix[constraint_idx][x_pos_idx] = (double)rhs_values[constraint_idx].first;
			constraints_matrix[constraint_idx][y_pos_idx] = (double)rhs_values[constraint_idx].second;

		}

		// debug_print();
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

		return IntPair{ nums[0], nums[1] };
	}

	void swap_rows(const int r1, const int r2)
	{
		assert(r1 != r2);

		vector<double> swap = move(constraints_matrix[r1]);
		constraints_matrix[r1] = move(constraints_matrix[r2]);
		constraints_matrix[r2] = move(swap);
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
		// debug_print();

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

		//cout << "Sort matrix ====================================================\n";
		//debug_print();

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
		//cout << "Eliminate ====================================================\n";
		//debug_print();
	}

	bool find_landmark_pos(const string& landmark_name, IntPair& pos)
	{
		const size_t landmark_idx = landmark_indices[landmark_name];

		for (int i = 0; i < constraints_matrix.size(); i++)
		{
			if (constraints_matrix[i][landmark_idx] != 0)
			{
				pos = IntPair((int64_t)constraints_matrix[i][landmark_indices.size() - 2], (int64_t)constraints_matrix[i][landmark_indices.size() - 1]);
				return true;
			}
		}

		return false;
	}

	void debug_print()
	{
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

	// Maps landmark name to it's column index
	map<string, int64_t> landmark_indices;

	// For debug
	vector<string> constraint_header;

	// Contraints + rhs
	vector<vector<double>> constraints_matrix;
};

static void day_7()
{
	LinearSystem linear_system;
	linear_system.load_constraints("day7");
	linear_system.solve();

	IntPair shovel_pos;
	if (linear_system.find_landmark_pos(string("SHOVEL"), shovel_pos))
	{
		cout << "SHOVEL is at (" << shovel_pos.first << ", " << shovel_pos.second << ")\n";
	}

	IntPair x_pos;

	if (linear_system.find_landmark_pos(string("X"), x_pos))
	{
		cout << "X is at (" << x_pos.first << ", " << x_pos.second << ")\n";
	}
}
