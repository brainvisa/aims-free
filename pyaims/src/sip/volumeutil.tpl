%ModuleCode
#include <cartodata/volume/volumeutil.h>
%End

namespace carto
{
bool isSameVolumeSize( const Volume_%Template1typecode% & v1,
                       const Volume_%Template2typecode% & v2 ) /ReleaseGIL/;
bool isSameVolumeSize( const rc_ptr_Volume_%Template1typecode% & v1,
                       const rc_ptr_Volume_%Template2typecode% & v2 );
bool isSameVolume( const Volume_%Template1typecode% & v1,
                   const Volume_%Template2typecode% & v2 ) /ReleaseGIL/;
bool isSameVolume( const rc_ptr_Volume_%Template1typecode% & v1,
                   const rc_ptr_Volume_%Template2typecode% & v2 ) /ReleaseGIL/;

};
