
#include "Common.h"
#include "Eigen/Dense"


static void verify_7_2()
{
	Eigen::MatrixXd M(8, 9);
	Eigen::MatrixXd b(8, 2);
	//			A			B			C			D			E			F			G			H		SHOVEL
	M <<		1,			0,			0,			0,			0,			0,			0,			0,		0,			// A is at 10606, 13707.
				-1,			1,			0,			0,			0,			0,			0,			0,		0,			// B is + 17, -161 from A
				0,			0,			1,			-1,			0,			0,			0,			0,		0,			// C is - 91, +60 from D
				0,			0,			0,			0,			1,			0,			0,			0,		0,			// E is at 10379, 13888
				0,			0,			0,			0,			0,			0,			1,			-1,		0,			// G is + 0, -0 from H	
				0,			0,			-0.5,		0,			0,			-0.5,		0.,			0.,		1,			// SHOVEL is between F and C
				0,			0,			0,			0,			0,			1,			0,			0,		0,			// F is at 9960, 13817
				0,			-0.5,		0,			1,			-0.5,		0,			0,			0,		0;			// D is between E and B*/

	b <<		10606,		13707,
				17,			-161,
				-91,		60,
				10379,		13888,
				0,			0,
				0,			0,
				9960,		13817,
				0,			0;
	Eigen::MatrixXd P = M.colPivHouseholderQr().solve(b);   // 8 x 2: row i = (x, y) of variable i

	const char* names = "ABCDEFGH";
	for (int i = 0; i < 9; ++i)
		std::cout << names[i] << " = (" << P(i, 0) << ", " << P(i, 1) << ")\n";

	std::cout << "Residual: " << (M * P - b).norm() << "\n";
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
//	verify_6_2();

	verify_7_2();
}
