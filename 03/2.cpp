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
	for( int y{ 0 }; y != m.size() - 1; ++y )
		for( int x{ 0 }; x != m[ y ].size() - 1; ++x )
			if( m[ y ][ x ] == '#' )
				for( int dx{ 1 }; dx != m[ y ].size() - x; ++dx )
					for( int dy{ 0 }; dy != m.size() - y; ++dy )
						if( m[ y + dy ][ x + dx ] == '#' )
						{
							if( ( ( x - dy ) < 0 ) || ( ( y + dx ) >= m.size() ) )
								continue;
							if( ( ( x - dy + dx ) < 0 ) || ( ( y + dx + dy ) >= m.size() ) )
								continue;

							if( ( m[ y + dx ][ x - dy ] == '#' ) && ( m[ y + dx + dy ][ x - dy + dx ] == '#' ) )
								++squares;
						}

	std::cout << "result = " << squares << std::endl;

	return 0;
}