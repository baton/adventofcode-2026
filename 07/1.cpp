#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <memory>
#include <iterator>


enum class loc_type
{
	at, dir, between
};

using coord_t = std::pair< int, int >;

coord_t operator+( coord_t const & a, coord_t const & b )
{
	return { a.first + b.first, a.second + b.second };
}

coord_t operator/( coord_t const & a, int const d )
{
	return { a.first / d, a.second / d };
}

std::ostream & operator<<( std::ostream & os, coord_t const & c )
{
	return os << c.first << "," << c.second;
}


using loc_t = std::tuple< loc_type, coord_t, std::string, std::string >;

coord_t eval( std::map< std::string, loc_t > const & locations, std::string const & l )
{
	auto const [ t, c, a, b ] = locations.at( l );

	switch( t )
	{
		case loc_type::at:
			return c;

		case loc_type::dir:
			{
				coord_t const x{ eval( locations, a ) };

				return c + x;
			}

		case loc_type::between:
			{
				coord_t const x{ eval( locations, a ) };
				coord_t const y{ eval( locations, b ) };

				return ( x + y ) / 2;
			}
	}

	return {};
}


coord_t coords( std::string const & s )
{
	coord_t r;
	std::size_t p{};
	r.first = std::stoi( s, &p );
	r.second = std::stoi( s.substr( p + 1 ) );
	return r;
}


int main( int argc, char * argv[] )
{
	if( argc < 2 )
		return 0;

	std::map< std::string, loc_t > locations;

	std::ifstream ifs( argv[ 1 ] );
	for( std::string s; std::getline( ifs, s ); )
	{
		std::istringstream iss( s );
		std::string l;
		iss >> l;

		std::string is;
		iss >> is;

		std::string t;
		iss >> t;

		if( t == "at" )
		{
			std::string c;
			iss >> c;
			
			locations.insert( { l, { loc_type::at, coords( c ), "", "" } } );
		}
		else if( t == "between" )
		{
			std::string c, d, e;
			iss >> c >> d >> e;

			locations.insert( { l, { loc_type::between, coord_t(), c, e } } );
		}
		else
		{
			std::string c, d;
			iss >> c >> d;

			locations.insert( { l, { loc_type::dir, coords( t ), d, "" } } );
		}
	}

	coord_t const shovel{ eval( locations, "SHOVEL" ) };

	std::cout << "result = " << shovel << std::endl;

	return 0;
}