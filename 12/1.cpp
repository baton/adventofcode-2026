#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <array>
#include <list>
#include <map>
#include <set>
#include <memory>


using maze_t = std::vector< std::string >;

// distance from entrance to exit in maze, 0 = no way
using dist_t = std::pair< std::array< std::array< std::size_t, 4 >, 4 >, std::array< bool, 4 > >;

using level_t = std::map< char, dist_t >;

level_t const mundane_rooms {
	{
		'.',
		{
			{{
				{ 0, 1, 1, 1 },
				{ 1, 0, 1, 1 },
				{ 1, 1, 0, 1 },
				{ 1, 1, 1, 0 }
			}},
			{ true, true, true, true }
		}
	},
	{
		'#',
		{
			{{
				{ 0, 0, 0, 0 },
				{ 0, 0, 0, 0 },
				{ 0, 0, 0, 0 },
				{ 0, 0, 0, 0 }
			}},
			{ false, false, false, false }
		}
	}
};


enum door_t : std::size_t
{
	T, L, B, R
};
constexpr door_t const doors[]{ T, L, B, R };
constexpr door_t const adjacent[]{ B, R, T, L };

using coord_t = std::pair< int, int >;

coord_t get_door( maze_t const & maze, door_t const door )
{
	switch( door )
	{
		case T: return { maze.size() / 2, 0 };
		case B: return { maze.size() / 2, maze.size() - 1 };
		case L: return { 0, maze.size() / 2 };
		case R: return { maze.size() - 1, maze.size() / 2 };
	}

	return {};
}

constexpr coord_t const dirs[]
{
	{ 0, -1 }, { -1, 0 }, { 0, 1 }, { 1, 0 }
};

coord_t operator+( coord_t const & a, coord_t const & b )
{
	return { a.first + b.first, a.second + b.second };
}

std::size_t walk_maze( maze_t const & maze, door_t const a, door_t const b, level_t const & level )
{
	auto has = [ &maze ]( coord_t const & p ) -> bool
	{
		return ( p.first >= 0 ) && ( p.first < maze[ 0 ].size() )
			&& ( p.second >= 0 ) && ( p.second < maze.size() );
	};

	auto get = [ &maze ]( coord_t const & p ) -> char
	{
		return maze[ p.second ][ p.first ];
	};

	std::set< coord_t > visited;
	std::list< std::tuple< coord_t, door_t, std::size_t > > front;
	front.emplace_back( get_door( maze, a ), a, 0 );
	coord_t const f{ get_door( maze, b ) };

	while( !front.empty() )
	{
		auto const [ p, d, l ] = front.front(); front.pop_front();
		if( visited.count( p ) )
			continue;

		visited.emplace( p );

		dist_t const & m{ level.at( get( p ) ) };
		if( p == f )
			return l + m.first[ d ][ b ];

		for( door_t const e : doors )
		{
			if( m.first[ d ][ e ] == 0 )
				continue;

			coord_t const q{ p + dirs[ e ] };
			if( !has( q ) )
				continue;

			dist_t const & x{ level.at( get( q ) ) };
			if( !x.second[ adjacent[ e ] ] )
				continue;

			front.emplace_back( q, adjacent[ e ], l + m.first[ d ][ e ] );
		}
	}

	return 0;
}

dist_t run_maze( maze_t const & maze, level_t const & level )
{
	dist_t d{};

	for( door_t const a : doors )
		for( std::size_t b{ a + 1 }; b != 4; ++b )
			 d.first[ a ][ b ] = d.first[ b ][ a ] = walk_maze( maze, a, static_cast< door_t >( b ), level );

	for( door_t const a : doors )
	{
		d.second[ a ] = false;
		for( door_t const b : doors )
			d.second[ a ] = d.second[ a ] || ( d.first[ a ][ b ] != 0 );
	}

	return d;
}


int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::vector< level_t > levels;
	levels.emplace_back();	

	std::map< char, maze_t > rooms;

	std::ifstream ifs( argv[ 1 ] );
	while( !ifs.eof() )
	{
		std::string rs, t;
		std::getline( ifs, rs );
		std::getline( ifs, t );

		std::vector< std::string > recursive;
		for( std::string s; std::getline( ifs, s ) && !s.empty(); )
			recursive.push_back( s );

		std::vector< std::string > mundane;
		for( std::string s; std::getline( ifs, s ) && !s.empty(); )
			mundane.push_back( s );

		std::getline( ifs, t );

		rooms.emplace( rs[ 6 ], recursive );
		levels.back().emplace( rs[ 6 ], run_maze( mundane, mundane_rooms ) );
	}

	for( std::size_t step{ 0 }; step != 9; ++step )
	{
		level_t & level{ levels.emplace_back() };
		level_t const & previous{ *std::prev( levels.end(), 2 ) };
		for( auto const & [ name, room ]: rooms )
			level.emplace( name, run_maze( room, previous ) );
	}

	std::cout << "result = " << levels.back()[ 'T' ].first[ L ][ R ] - 1 << std::endl;

	return 0;
}