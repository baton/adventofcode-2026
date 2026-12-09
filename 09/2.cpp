#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <memory>
#include <cmath>


enum trace : std::uint8_t
{
	V = 0b000001,
	H = 0b000010,
	F = 0b000100,
	S = 0b001000, // 7
	L = 0b010000,
	J = 0b100000,

	O = 0,
	D = V | H | F | S | L | J,

	LF = H | S | J,
	RT = H | F | L,
	UP = V | L | J,
	DN = V | F | S,
};

constexpr bool fin( std::uint8_t const t ) noexcept
{
	switch( t )
	{
		case V:
		case H:
		case F:
		case S:
		case L:
		case J:
		case O:
			return true;
	}

	return false;
}

constexpr std::tuple< std::uint8_t, int, int, std::uint8_t > direct[]
{
	{ LF, -1,  0, RT },
	{ RT,  1,  0, LF },
	{ UP,  0, -1, DN },
	{ DN,  0,  1, UP },
};

std::tuple< std::uint8_t, int, int, std::uint8_t, int, int, std::uint8_t > between[]
{
	{ V,  0, -1, DN,  0,  1, UP },
	{ H, -1,  0, RT,  1,  0, LF },
	{ F,  1,  0, LF,  0,  1, UP },
	{ L,  1,  0, LF,  0, -1, DN },
	{ S, -1,  0, RT,  0,  1, UP },
	{ J, -1,  0, RT,  0, -1, DN },
};

constexpr std::pair< int, int > next( std::uint8_t const t, int const dx, int const dy ) noexcept
{
	for( auto const & [ c, u, v, a, p, q, b ] : between )
		if( t == c )
		{
			if( ( dx == u ) && ( dy == v ) )
				return { p, q };
			else
				return { u, v };
		}

	return {};
}

constexpr std::uint8_t direction( int const dx, int const dy ) noexcept
{
	for( auto const & [ d, u, v, t ] : direct )
		if( ( u == dx ) && ( v == dy ) )
			return d;
	return 0;
}

constexpr std::uint64_t req( std::uint8_t const t ) noexcept
{
	switch( t )
	{
		case V: return 2ULL;
		case H: return 3ULL;
		case F: return 5ULL;
		case S: return 7ULL;
		case L: return 11ULL;
		case J: return 13ULL;
	}

	return 0ULL;
}

void reduce( std::vector< std::vector< std::uint8_t > > & board )
{
	auto has = [ &board ]( int const x, int const y ) noexcept -> bool
	{
		return ( x >= 0 ) && ( x < board[ 0 ].size() )
			&& ( y >= 0 ) && ( y < board.size() );
	};

	auto get = [ &board, &has ]( int const x, int const y ) noexcept -> std::uint8_t
	{
		return has( x, y ) ? board[ y ][ x ] : 0;
	};

	while( true )
	{
		bool changed{ false };

		for( int y{ 0 }; y != board.size(); ++y )
			for( int x{ 0 }; x != board[ y ].size(); ++x )
			{
				std::uint8_t & t{ board[ y ][ x ] };
				if( fin( t ) )
					continue;

				for( auto const & [ c, u, v, d ] : direct )
					if( ( ( t & c ) != 0 ) && ( ( get( x + u, y + v ) & d ) == 0 ) )
					{
						t &= ~c;

						changed = true;
					}

				if( fin( t ) )
					continue;

				for( auto const & [ c, u, v, a, p, q, b ] : between )
					if( ( ( t & c ) != 0 )
						&& ( ( get( x + u, y + v ) & a ) != 0 ) && fin( get( x + u, y + v ) )
						&& ( ( get( x + p, y + q ) & b ) != 0 ) && fin( get( x + p, y + q ) ) )
					{
						t = c;

						changed = true;

						break;
					}
			}

		if( !changed )
			break;
	}
}

void reduce_ends( std::vector< std::vector< std::uint8_t > > & board, std::set< std::tuple< int, int, int, int > > & ends )
{
	auto has = [ &board ]( int const x, int const y ) noexcept -> bool
	{
		return ( x >= 0 ) && ( x < board[ 0 ].size() )
			&& ( y >= 0 ) && ( y < board.size() );
	};

	auto get = [ &board, &has ]( int const x, int const y ) noexcept -> std::uint8_t
	{
		return has( x, y ) ? board[ y ][ x ] : 0;
	};

	while( true )
	{
		reduce( board );

		bool changed{ false };
		ends.clear();

		for( int y{ 0 }; y != board.size(); ++y )
			for( int x{ 0 }; x != board[ y ].size(); ++x )
			{
				std::uint8_t & t{ board[ y ][ x ] };
				if( fin( t ) )
					continue;

				for( auto const & [ c, u, v, d ] : direct )
					if( ( ( t & c ) != 0 )
						&& ( ( get( x + u, y + v ) & d ) != 0 ) && fin( get( x + u, y + v ) ) )
					{
						std::uint8_t p{ t };
						t &= c;

						if( p != t )
							changed = true;

						ends.emplace( x, y, x + u, y + v );
					}
			}

		if( !changed )
			break;
	}
}


int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::ifstream ifs( argv[ 1 ] );

	std::vector< std::vector< std::uint8_t > > board;

	for( std::string s; std::getline( ifs, s ); )
	{
		std::vector< std::uint8_t > & line{ board.emplace_back() };
		for( char const c : s )
			switch( c )
			{
				case '#': line.push_back( O ); break;

				case '|': line.push_back( V ); break;
				case '-': line.push_back( H ); break;
				case 'F': line.push_back( F ); break;
				case '7': line.push_back( S ); break;
				case 'L': line.push_back( L ); break;
				case 'J': line.push_back( J ); break;

				case '.': line.push_back( D ); break;

				default: break;
			}
	}

	while( true )
	{
		std::set< std::tuple< int, int, int, int > > ends;
		reduce_ends( board, ends );
		if( ends.empty() )
			break;

		for( auto const & e : ends )
		{
			auto [ x, y, p, q ] = e;
			int const x0{ x };
			int const y0{ y };

			while( fin( board[ q ][ p ] ) )
			{
				auto const [ u, v ]{ next( board[ q ][ p ], x - p, y - q ) };
				x = p;
				y = q;
				p = p + u;
				q = q + v;
			}

			int const dx{ p - x0 };
			int const dy{ q - y0 };

			if( ( ( x0 == p ) && ( std::abs( dy ) == 1 ) )
				|| ( ( y0 == q ) && ( std::abs( dx ) == 1 ) ) )
			{
				std::uint8_t const b0{ board[ y0 ][ x0 ] };
				board[ y0 ][ x0 ] &= ~direction( dx, dy );

				std::uint8_t const e0{ board[ q ][ p ] };
				board[ q ][ p ] &= ~direction( -dx, -dy );

				if( ( b0 != board[ y0 ][ x0 ] ) || ( e0 != board[ q ][ p ] ) )
					break;
			}
		}
	}

	std::uint64_t ms{ 0ULL };
	for( std::size_t y{ 0 }; y != board.size(); ++y )
		for( std::size_t x{ 0 }; x != board[ y ].size(); ++x )
			ms += req( board[ y ][ x ] ) * ( 1 + y + x * 1000 );

	std::cout << "result = " << ms << std::endl;

	return 0;
}