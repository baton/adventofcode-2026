#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>


int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::ifstream ifs( argv[ 1 ] );

	std::string t0, seed, t1, t2, sstart, t3, t4, slength;
	ifs >> t0 >> seed >> t1 >> t2 >> sstart >> t3 >> t4 >> slength;

	std::size_t const start{ std::stoull( sstart ) + 100000000000000ULL };
	std::size_t const length{ std::stoull( slength ) };

	std::size_t const nmax{ static_cast< std::size_t >( ( std::sqrt( 1 + 8 * ( start + length - seed.length() ) ) - 1 ) / 2 ) + 1 };

	std::vector< std::size_t > password;
	for( std::size_t i{ start }; i != start + length; ++i )
		password.push_back( i - 1 );

	std::size_t nn{ nmax };
	while( nn != 0 )
	{
		std::size_t lx{ seed.length() + nn * ( nn + 1 ) / 2 } ;
		--nn;
		std::size_t lp{ seed.length() + nn * ( nn + 1 ) / 2 };

		for( auto & i : password )
			if( lp <= i )
				i = ( nn - 1 ) + ( lx - i );
	}

	std::string pass;
	for( auto const i : password )
		pass.push_back( seed[ i ] );

	std::cout << "result = " << pass << std::endl;

	return 0;
}