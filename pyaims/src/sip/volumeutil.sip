%ModuleCode
#include <cartodata/volume/volumeutil.h>
%End

namespace carto
{
bool isSameHeader( const carto::GenericObject & h1,
                   const carto::GenericObject & h2,
                   const set_STRING & filtered_props = {} ) /ReleaseGIL/;

bool isSameHeader( const carto::Object h1, const carto::Object h2,
                   const set_STRING & filtered_props = {} ) /ReleaseGIL/;

};
