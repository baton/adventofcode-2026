#include <iostream>
#include <fstream>
#include <iterator>
#include <algorithm>


namespace wp
{
	enum waypoints : std::size_t
	{
		r, o, y, g, b, v,
		x
	};

	waypoints to_wp( char const c ) noexcept
	{
		char const s[]{ "oygbvr" };
		if( auto const i{ std::find( std::begin( s ), std::end( s ), c ) }; i != std::end( s ) )
			return static_cast< waypoints >( std::distance( std::begin( s ), i ) );
		return waypoints::x;
	}
}

int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::ifstream ifs( argv[ 1 ] );
	std::string s;
	ifs >> s;

	std::sort( s.begin(), s.end(),
		[]( char const a, char const b ) -> bool
		{
			return wp::to_wp( b ) < wp::to_wp( a );
		}
	);

	wp::waypoints current{ wp::to_wp( s[ 0 ] ) };
	std::size_t distance{ 0ULL };
	for( char const c : s )
	{
		wp::waypoints const next{ wp::to_wp( c ) };
		if( next <= current )
			distance += wp::x;
		distance += next - current;
		current = next;
	}

	std::cout << "result = " << distance << std::endl;

	return 0;
}