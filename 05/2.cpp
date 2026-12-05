#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <iterator>
#include <memory>
#include <numeric>


enum class op
{
	id, mul, div, rep, oct, bksp
};

using op_t = std::tuple< op, std::size_t, std::size_t >;

op_t ops( std::string const & s )
{
	switch( s.length() )
	{
		case 3: // [A]
			return { op::id, s[ 1 ] - '0', 0ULL };
		case 4: // [*A] [/A]
			return { s[ 1 ] == '*' ? op::mul : op::div, s[ 2 ] - '0', 0ULL };
		case 5: // [oct]
			return { op::oct, 0ULL, 0ULL };
		case 6: // [A->B] [bksp]
			if( s[ 1 ] == 'b' )
				return { op::bksp, 0ULL, 0ULL };
			else
				return { op::rep, s[ 1 ] - '0', s[ 4 ] - '0' };
	}

	return { op::id, 0ULL, 0ULL };
}

std::size_t op_eval( std::size_t const v, op_t const op )
{
	auto const [ o, a, b ] = op;

	std::size_t n{ v };
	switch( o )
	{
		case op::id:
			n = n * 10 + a; break;
		case op::mul:
			n *= a; break;
		case op::div:
			n /= a; break;
		case op::rep:
			{
				std::string s{ std::to_string( n ) };
				for( char & c : s )
					if( ( c - '0' ) == a )
						c = b + '0';
				n = std::stoull( s );
			}
			break;
		case op::oct:
			{
				std::string s; s.reserve( 128 );
				std::snprintf( s.data(), s.capacity(), "%oz", n );
				n = std::stoull( s );
			}
			break;
		case op::bksp:
			n /= 10; break;
	}

	if( n >= 10000 )
		return v;

	return n;
}


int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::ifstream ifs( argv[ 1 ] );

	std::vector< op_t > buttons;
	for( auto i{ std::istream_iterator< std::string >( ifs )}; i !=  std::istream_iterator< std::string >(); ++i )
		buttons.push_back( ops( *i ) );

	std::set< std::pair< std::size_t, op_t > > ways;
	for( auto const & op : buttons )
		ways.emplace( 0ULL, op );

	while( true )
	{
		std::size_t const x{ ways.size() };

		for( auto const & [ n, op ] : ways )
			for( auto const & on : buttons )
				ways.emplace( op_eval( n, op ), on );

		if( ways.size() == x )
			break;
	}

	std::set< std::size_t > nums;
	for( auto const & [ n, op ] : ways )
		nums.insert( n );

	std::size_t const sum{
		std::accumulate( nums.cbegin(), nums.cend(), 0ULL )
	};

	std::cout << "result = " << sum << std::endl;

	return 0;
}