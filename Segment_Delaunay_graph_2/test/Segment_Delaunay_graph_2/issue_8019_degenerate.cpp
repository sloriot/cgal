// Degenerate configurations found while fixing issue #8019: sites tangent to
// a common circle, for which the conflict tests must be consistent

#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
#include <CGAL/Exact_rational.h>
#include <CGAL/Simple_cartesian.h>
#include <CGAL/Segment_Delaunay_graph_traits_2.h>
#include <CGAL/Segment_Delaunay_graph_filtered_traits_2.h>

#include <cassert>

template <class Gt>
void test()
{
  typedef typename Gt::Point_2 Point_2;
  typedef typename Gt::Site_2  Site_2;

  Gt gt;

  {
    // The four sites are tangent to the circle with center (23/3, 43/9) and
    // radius 25/9; q is an endpoint of s.
    Site_2 t = Site_2::construct_site_2(Point_2(10, 2), Point_2(6, 2));
    Site_2 s = Site_2::construct_site_2(Point_2(6, 7), Point_2(10, 10));
    Site_2 q = Site_2::construct_site_2(Point_2(6, 7));
    Site_2 r = Site_2::construct_site_2(Point_2(5, 4));

    typename Gt::Vertex_conflict_2 conflict = gt.vertex_conflict_2_object();
    assert(conflict(s, q, r, t) == CGAL::ZERO);
    assert(conflict(q, r, s, t) == CGAL::ZERO);
    assert(conflict(r, s, q, t) == CGAL::ZERO);
    assert(conflict(t, s, q, r) == CGAL::ZERO);
  }

  {
    // five cocircular points: the Voronoi edge of p and q is degenerate
    Site_2 p = Site_2::construct_site_2(Point_2( 5,  0));
    Site_2 r = Site_2::construct_site_2(Point_2( 3,  4));
    Site_2 q = Site_2::construct_site_2(Point_2(-5,  0));
    Site_2 s = Site_2::construct_site_2(Point_2( 0, -5));
    Site_2 t = Site_2::construct_site_2(Point_2(-3, -4));

    assert(! gt.finite_edge_interior_conflict_2_object()(q, p, r, s, t,
                                                         CGAL::ZERO));
  }
}

int main()
{
  typedef CGAL::Exact_predicates_inexact_constructions_kernel K;
  typedef CGAL::Simple_cartesian<CGAL::Exact_rational>        EK;

  test<CGAL::Segment_Delaunay_graph_traits_without_intersections_2<
         EK, CGAL::Integral_domain_without_division_tag> >();
  test<CGAL::Segment_Delaunay_graph_filtered_traits_without_intersections_2<
         K, CGAL::Field_with_sqrt_tag> >();
  test<CGAL::Segment_Delaunay_graph_filtered_traits_2<
         K, CGAL::Field_with_sqrt_tag> >();

  return 0;
}
