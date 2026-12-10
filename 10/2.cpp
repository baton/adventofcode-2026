#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <memory>


constexpr std::pair< int, int > const dirs[]
{
	{ -1, 0 }, { 1, 0 }, { 0, 1 }, { 0, -1 }
};

using coord_t = std::pair< std::size_t, std::size_t > ;
using pos_t = std::vector< coord_t >;
using distance_map_t = std::map< coord_t, std::size_t >;


distance_map_t precalc( std::vector< std::string > const & field, std::size_t const p, std::size_t const q )
{
	distance_map_t result;

	std::set< coord_t > visited;
	std::list< std::tuple< std::size_t, std::size_t, std::size_t > > front;

	front.emplace_back( p, q, 0ULL );

	while( !front.empty() )
	{
		auto const [ x, y, l ] = front.front(); front.pop_front();
		if( visited.count( { x, y } ) )
			continue;

		visited.emplace( x, y );
		result.emplace( coord_t{ x, y }, l );

		for( auto const & [ u, v ] : dirs )
			if( field[ y + v ][ x + u ] != '#' )
				front.emplace_back( x + u, y + v, l + 1 );
	}

	return result;
}

std::size_t run( std::vector< std::string > const & field )
{
	pos_t starts;
	for( std::size_t p{ field[ 1 ].find( "@" ) }; p != std::string::npos; p = field[ 1 ].find( "@", p + 1 ) )
		starts.emplace_back( p, 1 );

	pos_t ends;
	for( std::size_t p{ field[ field.size() - 2 ].find( "S" ) }; p != std::string::npos; p = field[ field.size() - 2 ].find( "S", p + 1 ) )
		ends.emplace_back( p, field.size() - 2 );

	std::vector< distance_map_t > distances;
	for( auto const & [ p, q ] : ends )
		distances.emplace_back( precalc( field, p, q ) );

	auto dist = [ &distances ]( pos_t const & p ) -> std::size_t
	{
		std::size_t m{ 0ULL };
		for( std::size_t i{ 0 }; i != p.size(); ++i )
			m = std::max( m, distances[ i ][ p[ i ] ] );
		return m;
	};

	using item_t = std::tuple< pos_t, std::size_t, std::size_t >;

	struct compare_t
	{
		constexpr bool operator()( item_t const & a, item_t const & b ) const noexcept
		{
			return std::get< 2 >( b ) < std::get< 2 >( a );
		}
	};

	std::set< pos_t > visited;
	std::priority_queue< item_t, std::vector< item_t >, compare_t > front;

	front.emplace( starts, 0ULL, dist( starts ) );

	while( !front.empty() )
	{
		auto const [ a, l, _ ] = front.top(); front.pop();
		if( visited.count( a ) )
			continue;

		if( a == ends )
			return l;

		visited.emplace( a );

		for( auto const & [ u, v ] : dirs )
		{
			pos_t b;
			for( auto const & [ x, y ] : a )
				if( field[ y + v ][ x + u ] != '#' )
					b.emplace_back( x + u, y + v );
				else
					b.emplace_back( x, y );

			if( b == a )
				continue;
			if( visited.count( b ) )
				continue;

			std::size_t const m{ dist( b ) };
			front.emplace( std::move( b ), l + 1, l + 1 + m );
		}
	}

	return 0ULL;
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