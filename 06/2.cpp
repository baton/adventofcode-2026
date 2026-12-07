#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <list>
#include <map>
#include <set>
#include <memory>
#include <iterator>
#include <algorithm>


constexpr int sqr( int const x ) noexcept
{
	return x * x;
}


int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::ifstream ifs( argv[ 1 ] );

	std::map< int, std::set< int > > lights;
	for( std::string line; std::getline( ifs, line ); )
	{
		std::size_t p{ 0ULL };
		int const x{ std::stoi( line, &p ) };

		std::istringstream iss( line.substr( p + 1 ) );
		for( std::string s; std::getline( iss, s, ',' ); )
		{
			int const y{ std::stoi( s ) };

			lights[ x ].insert( y );
			lights[ y ].insert( x );
		}
	}

	std::map< int, std::pair< int, int > > grid;

	auto const si{ std::find_if( lights.cbegin(), lights.cend(),
		[]( auto const a ) -> bool
		{
			return a.second.size() == 2;
		}
	) };
	if( si == lights.cend() )
		return 0;

	int x{ 0 }, y{ 0 };

	for( int i{ si->first }; ; )
	{
		grid[ i ] = { x, y };

		if( ( i != si->first ) && ( lights[ i ].size() == 2 ) )
			break;

		++x;

		i = *std::find_if(
			lights[ i ].cbegin(), lights[ i ].cend(),
			[ &i, &lights, &grid ]( int const u ) -> bool
			{
				return ( u != i ) && ( lights[ u ].size() < 4 ) && ( grid.count( u ) == 0 );
			}
		);
	}

	for( int j{ *si->second.crbegin() }; ; )
	{
		x = 0;
		++y;

		for( int i{ j }; ; )
		{
			grid[ i ] = { x, y };

			if( ( i != j ) && ( lights[ i ].size() == lights[ j ].size() ) )
				break;

			++x;

			i = *std::find_if(
				lights[ i ].cbegin(), lights[ i ].cend(),
				[ &lights, &grid ]( int const u ) -> bool
				{
					if( grid.count( u ) != 0 )
						return false;
					return std::count_if( lights[ u ].cbegin(), lights[ u ].cend(),
						[ &grid ]( int const v ) -> bool
						{
							return grid.count( v ) != 0;
						}
					) == 2;
				}
			);
		}

		if( lights[ j ].size() == 2 )
			break;

		j = *std::find_if(
			lights[ j ].cbegin(), lights[ j ].cend(),
			[ &grid ]( int const x ) -> bool
			{
				return grid.count( x ) == 0;
			}
		);
	}

	std::vector< std::set< std::pair< int, int > > > circles;
	for( auto const [ i, u, v ] : { std::tuple< int, int, int >{ 1, 47, 30 }, { 2, 29, 59 }, { 3, 56, 35 } }  )
	{
		int const d2{ sqr( grid[ 2026 ].first - grid[ i ].first ) + sqr( grid[ 2026 ].second - grid[ i ].second ) };

		std::set< std::pair< int, int > > & circle{ circles.emplace_back() };
		for( int a{ u - x }; a != u + x; ++a )
			for( int b{ v - y }; b != v + y; ++b )
				if( ( sqr( a - u ) + sqr( b - v ) ) == d2 )
					circle.emplace( a, b );
	}

	auto [ rx, ry ] = *std::find_if( circles[ 0 ].cbegin(), circles[ 0 ].cend(),
		[ &circles ]( auto const p ) -> bool
		{
			return ( circles[ 1 ].count( p ) != 0 ) && ( circles[ 2 ].count( p ) != 0 );
		}
	);

	std::cout << "result = " << rx << "," << ry << std::endl;

	return 0;
}