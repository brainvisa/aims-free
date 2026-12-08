#include <cartodata/volume/volumeutil.h>

using namespace std;

namespace carto
{

  bool isSameHeader( const GenericObject & h1, const GenericObject & h2,
                     const std::set<std::string> & filtered_props )
  {
    // cout << "isSameHeader " << h1.size() << " / " << h2.size() << endl;
    const std::set<std::string> *filt = &filtered_props;
    static std::set<std::string> def_props;
    if( filtered_props.empty() )
    {
      filt = &def_props;
      if( def_props.empty() )
      {
        def_props = { "uuid", "volume_dimension", "voxel_size", "data_type" };
      }
    }
    Object it1, it2;
    std::string key;
    for( it1 = h1.objectIterator(); it1->isValid(); it1->next() )
    {
      key = it1->key();
      if( filt->find( key ) != filt->end() )
         continue;
      try
      {
        it2 = h2.getProperty( key );
      }
      catch( ... )
      {
        return false;
      }
      if( *it1->currentValue() != *it2 )
        return false;
    }
    for( it2=h2.objectIterator(); it2->isValid(); it2->next() )
    {
      key = it2->key();
      if( filt->find( key ) != filt->end() )
         continue;
      if( !h1.hasProperty( key ) )
          return false;
    }

    // treat specifically volume_dimension and voxel_size
    Object s1, s2;
    try
    {
      Object s1 = h1.getProperty( "volume_dimension" );
    }
    catch( ... )
    {
      if( h2.hasProperty( "volume_dimension" ) )
        return false;
    }
    if( s1 )
    {
      try
      {
        s2 = h2.getProperty( "volume_dimension" );
      }
      catch( ... )
      {
        return false;
      }
      for( it1=s1->objectIterator(), it2=s2->objectIterator();
           it1->isValid() && it2->isValid(); it1->isValid(), it2->isValid() )
        if( int( it1->currentValue()->getScalar() )
            != int( it2->currentValue()->getScalar() ) )
          return false;
        for( ; it1->isValid(); it1->isValid() )
          if( int( it1->currentValue()->getScalar() ) != 1 )
            return false;
        for( ; it2->isValid(); it2->isValid() )
          if( int( it2->currentValue()->getScalar() ) != 1 )
            return false;
    }

    s1.reset( 0 );
    try
    {
      Object s1 = h1.getProperty( "voxel_size" );
    }
    catch( ... )
    {
      if( h2.hasProperty( "voxel_size" ) )
        return false;
    }
    if( s1 )
    {
      try
      {
        s2 = h2.getProperty( "voxel_size" );
      }
      catch( ... )
      {
        return false;
      }
      for( it1=s1->objectIterator(), it2=s2->objectIterator();
           it1->isValid() && it2->isValid(); it1->next(), it2->next() )
        if( it1->currentValue()->getScalar()
            != it2->currentValue()->getScalar() )
          return false;
        for( ; it1->isValid(); it1->next() )
          if( it1->currentValue()->getScalar() != 1. )
            return false;
        for( ; it2->isValid(); it2->next() )
          if( it2->currentValue()->getScalar() != 1. )
            return false;
    }

    return true;
  }

}
