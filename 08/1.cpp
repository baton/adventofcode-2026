#include <iostream>
#include <fstream>
#include <string>


int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::ifstream ifs( argv[ 1 ] );

	std::string t0, seed, t1, t2, sstart, t3, t4, slength;
	ifs >> t0 >> seed >> t1 >> t2 >> sstart >> t3 >> t4 >> slength;

	std::size_t const start{ std::stoull( sstart ) };
	std::size_t const length{ std::stoull( slength ) };

	std::string s( seed );
	for( std::size_t n{ 1 }; s.length() < start + length; ++n )
	{
		std::string const t{ s.substr( n - 1, n ) };
		s.append( t.crbegin(), t.crend() );
	}

	std::cout << "result = " << s.substr( start - 1, length ) << std::endl;

	return 0;
}