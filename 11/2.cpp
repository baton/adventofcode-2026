#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <list>
#include <vector>
#include <memory>
#include <algorithm>


int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::ifstream ifs( argv[ 1 ] );

	std::list< std::string > program;
	for( std::string s; std::getline( ifs, s ); )
		program.push_front( s );

	std::vector< std::pair< std::int64_t, std::int64_t > > ids;
	ids.emplace_back( 2026, 2027 );

	for( auto const & s : program )
	{
		std::istringstream iss( s );

		std::string acc1, assign, arg1, op, arg2;
		iss >> acc1 >> assign >> arg1 >> op >> arg2;

		std::int64_t const arg{ op == "+" ? std::stoll( arg2 ) : std::stoll( arg1 ) };

		std::string if_, acc2, cmp;
		std::int64_t val;

		if( !iss.eof() )
			iss >> if_ >> acc2 >> cmp >> val;

		std::vector< std::pair< std::int64_t, std::int64_t > > i;

		for( auto const & [ p, q ] : ids )
		{
			std::int64_t a{ ( op == "+" ) ? p - arg : arg - p + 1 };
			std::int64_t b{ ( op == "+" ) ? q - arg : arg - q + 1 };
			if( b < a )
				std::swap( a, b );

			if( cmp.empty() )
			{
				i.emplace_back( a, b );
			}
			else if( cmp == "<" )
			{
				i.emplace_back( a, std::min( b, val ) );
				i.emplace_back( std::max( p, val ), q );
			}
			else
			{
				i.emplace_back( std::max( a, val + 1 ), b );
				i.emplace_back( p, std::min( q, val + 1 ) );
			}
		}

		std::sort( i.begin(), i.end() );

		ids.clear();

		for( auto const & [ p, q ] : i )
		{
			if( q <= p )
				continue;

			if( ids.empty() )
			{
				ids.emplace_back( p, q );
				continue;
			}

			auto & [ a, b ] = ids.back();
			if( p <= b )
			{
				if( b < q )
					b = q;
			}
			else
				ids.emplace_back( p, q );
		}
	}

	std::int64_t count{ 0LL };
	for( auto const & [ a, b ] : ids )
		count += b - a;

	std::cout << "result = " << count <<  std::endl;

	return 0;
}