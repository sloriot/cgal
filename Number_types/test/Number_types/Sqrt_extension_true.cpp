
#include "Sqrt_extension.h"

// With ACDE_TAG == Tag_true the root may be zero
template <class FP_TAG>
void test_zero_root()
{
  typedef CGAL::internal::Exact_field_selector<int>::Type NT;
  typedef CGAL::Sqrt_extension<NT, NT, CGAL::Tag_true, FP_TAG> EXT;

  const EXT x(NT(0), NT(3), NT(0));
  const EXT y(NT(0), NT(-2), NT(0));

  assert(CGAL::sign(x) == CGAL::ZERO);
  assert(CGAL::sign(y) == CGAL::ZERO);
  assert(CGAL::is_zero(x));
  assert(CGAL::compare(x, NT(0)) == CGAL::EQUAL);
  assert(CGAL::compare(x, y) == CGAL::EQUAL);
  assert(CGAL::compare(y, x) == CGAL::EQUAL);
  assert(CGAL::sign(EXT(NT(0), NT(-2), NT(5))) == CGAL::NEGATIVE);
}


int main(){
#ifdef CGAL_HAS_LEDA_ARITHMETIC_KERNEL
  sqrt_extension_test<CGAL::LEDA_arithmetic_kernel,CGAL::Tag_true>();
#endif // CGAL_HAS_LEDA_ARITHMETIC_KERNEL

#ifdef CGAL_HAS_CORE_ARITHMETIC_KERNEL
  sqrt_extension_test<CGAL::CORE_arithmetic_kernel,CGAL::Tag_true>();
#endif // CGAL_HAS_CORE_ARITHMETIC_KERNEL
  test_nt_converter();
  test_zero_root<CGAL::Tag_false>();
  test_zero_root<CGAL::Tag_true>();
  return 0;
}


