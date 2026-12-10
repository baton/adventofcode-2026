#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <memory>

constexpr std::pair< int, int > const dirs[]
{
	{ -1, 0 }, { 1, 0 }, { 0, 1 }, { 0, -1 }
};


std::size_t run_one( std::vector< std::string > const & field, std::size_t const p, std::size_t const q = 1 )
{
	std::set< std::pair< std::size_t, std::size_t > > visited;
	std::list< std::tuple< std::size_t, std::size_t, std::size_t > > front;

	front.emplace_back( p, q, 0ULL );

	while( !front.empty() )
	{
		auto const [ x, y, l ] = front.front(); front.pop_front();
		if( visited.count( { x, y } ) )
			continue;

		visited.emplace( x, y );

		if( field[ y ][ x ] == 'S' )
			return l;

		for( auto const & [ u, v ] : dirs )
			if( field[ y + v ][ x + u ] != '#' )
				front.emplace_back( x + u, y + v, l + 1 );
	}

	return 0ULL;
}


std::size_t run( std::vector< std::string > const & field )
{
	std::size_t sum{ 0ULL };

	for( std::size_t p{ field[ 1 ].find( "@" ) }; p != std::string::npos; p = field[ 1 ].find( "@", p + 1 ) )
		sum += run_one( field, p );

	return sum;
}


int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::ifstream ifs( argv[ 1 ] );

	std::size_t mul{ 1ULL };
	while( !ifs.eof() )
	{
		std::vector< std::string > field;

		for( std::string s; std::getline( ifs, s ); )
		{
			if( s.empty() )
				break;
			
			field.push_back( s );
		}

		mul *= run( field );
	}

	std::cout << "result = " << mul << std::endl;

	return 0;
}