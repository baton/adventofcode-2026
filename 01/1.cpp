#include <iostream>
#include <fstream>
#include <vector>
#include <iterator>
#include <map>
#include <algorithm>


int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::ifstream ifs( argv[ 1 ] );

	std::map< std::uint32_t, std::size_t > m;
	for( auto i{ std::istream_iterator< std::uint32_t >( ifs )}; i !=  std::istream_iterator< std::uint32_t >(); ++i )
		++m[ *i ];

	std::vector< std::uint32_t > ids;
	for( auto const & [ k, v ] : m )
		ids.push_back( k );

	std::sort( ids.begin(), ids.end(),
		[ &m ]( std::uint32_t const a, std::uint32_t const b ) -> bool
		{
			return m[ b ] < m[ a ];
		}
	);

	std::cout << "result = " << ( ids[ 0 ] * ids[ 1 ] * ids[ 2 ] ) << std::endl;

	return 0;
}