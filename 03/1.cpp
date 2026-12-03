#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iterator>


int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::ifstream ifs( argv[ 1 ] );
	std::vector< std::string > const m{ std::istream_iterator< std::string >( ifs ), std::istream_iterator< std::string >() };

	std::size_t squares{ 0ULL };
	for( std::size_t y{ 0 }; y != m.size() - 1; ++y )
		for( std::size_t x{ 0 }; x != m[ y ].size() - 1; ++x )
			if( m[ y ][ x ] == '#' )
				for( std::size_t d{ 1 }; d != std::min( m[ y ].size() - x, m.size() - y ); ++d )
					if( ( m[ y ][ x + d ] == '#' ) && ( m[ y + d ][ x ] == '#' ) && ( m[ y + d ][ x + d ] == '#' ) )
						++squares;

	std::cout << "result = " << squares << std::endl;

	return 0;
}