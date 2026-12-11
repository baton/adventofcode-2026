#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

// perl -e "\$acc=2026;while(<>){s/acc/\\\$acc/g;eval}print\$acc" input.txt

int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::ifstream ifs( argv[ 1 ] );

	std::int64_t acc{ 2026 };

	if( argc > 2 )
		acc = std::stoll( argv[ 2 ] );

	for( std::string s; std::getline( ifs, s ); )
	{
		std::istringstream iss( s );

		std::string acc1, assign, arg1, op, arg2;
		iss >> acc1 >> assign >> arg1 >> op >> arg2;

		if( !iss.eof() )
		{
			std::string if_, acc2, cmp;
			std::int64_t val;
			iss >> if_ >> acc2 >> cmp >> val;

			if( cmp == "<" )
			{
				if( acc >= val )
					continue;
			}
			else
			{
				if( acc <= val )
					continue;
			}
		}

		if( op == "+" )
			acc = acc + std::stoll( arg2 );
		else
			acc = std::stoll( arg1 ) - acc;
	}

	std::cout << "result = " << acc <<  std::endl;

	return 0;
}