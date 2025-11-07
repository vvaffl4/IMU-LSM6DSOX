#include <type_traits>

template <typename Type>
using In = typename std::conditional<
  std::is_scalar_v<Type>,
  typename std::conditional<
    std::is_pointer_v<Type>, 
    std::remove_pointer_t<Type> const* const, 
    const Type>::type, 
  const Type&>::type;

template <typename Type>
using Out = typename std::conditional<std::is_pointer_v<Type>,
  Type,
  Type&>::type;