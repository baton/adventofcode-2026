#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <iterator>
#include <algorithm>


int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::ifstream ifs( argv[ 1 ] );

	std::map< std::size_t, std::set< std::size_t > > lights;
	for( std::string line; std::getline( ifs, line ); )
	{
		std::size_t p{ 0ULL };
		std::size_t const x{ std::stoull( line, &p ) };

		std::istringstream iss( line.substr( p + 1 ) );
		for( std::string s; std::getline( iss, s, ',' ); )
		{
			std::size_t const y{ std::stoull( s ) };

			lights[ x ].insert( y );
			lights[ y ].insert( x );
		}
	}

	auto si{ std::find_if( lights.cbegin(), lights.cend(),
		[]( auto const a ) -> bool
		{
			return a.second.size() == 2;
		}
	) };
	if( si == lights.cend() )
		return 0;

	std::vector< std::size_t > diagonal;
	diagonal.push_back( si->first );

	for( std::size_t i{ si->first }, u{ *si->second.cbegin() }, v{ *si->second.crbegin() }; ; )
	{
		std::vector< std::size_t > a;
		std::set_intersection(
			lights[ u ].cbegin(), lights[ u ].cend(),
			lights[ v ].cbegin(), lights[ v ].cend(),
			std::back_inserter( a )
		);

		i = *std::find_if( a.cbegin(), a.cend(), [ &i ]( std::size_t const x ) -> bool { return x != i; } );
		diagonal.push_back( i );

		std::set< std::size_t > b( lights[ i ] );
		b.erase( u );
		b.erase( v );

		if( b.empty() )
			break;

		if( !b.empty() )
		{
			u = *b.cbegin();
			b.erase( u );
		}
		if( !b.empty() )
			v = *b.cbegin();
	}

	std::cout << "result = " << diagonal[ diagonal.size() / 2 ] << std::endl;

	return 0;
}