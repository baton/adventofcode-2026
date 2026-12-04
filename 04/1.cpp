#include <iostream>
#include <fstream>
#include <string>
#include <iterator>


int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::ifstream ifs( argv[ 1 ] );

	std::size_t count{ 0ULL };
	for( auto i{ std::istream_iterator< std::string >( ifs )}; i !=  std::istream_iterator< std::string >(); ++i )
	{
		std::string const & barcode{ *i };
		std::string probe;

		while( probe.length() != barcode.length() )
		{
			probe.push_back( barcode[ probe.length() ] );

			std::string s( probe );
			bool m{ true };
			for( std::size_t i{ probe.length() }; ( i != barcode.length() ) && m; ++i )
			{
				if( barcode[ i ] == '?' )
					continue;
				char & c{ s[ i % probe.length() ] };
				if( c == '?' )
				{
					c = barcode[ i ];
					continue;
				}
				m = ( c == barcode[ i ] );
			}
			if( m )
				break;
		}

		count += probe.length();
	}

	std::cout << "result = " << count << std::endl;

	return 0;
}