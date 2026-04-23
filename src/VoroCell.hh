// Voro++, a 3D cell-based Voronoi library
//
// Author   : Chris H. Rycroft (LBL / UC Berkeley)
// Email    : chr@alum.mit.edu
// Date     : August 30th 2011

/** \file VoroCell.hh
 * \brief Header file for the VoroCell and related classes. */

#ifndef VOROPP_VOROCELL_HH
#define VOROPP_VOROCELL_HH

#include <vector>

#include "config.hh"
#include "Common.hh"

namespace voro {

/** \brief A class representing a single Voronoi cell.
 *
 * This class represents a single Voronoi cell, as a collection of vertices
 * that are connected by edges. The class contains routines for initializing
 * the Voronoi cell to be simple shapes such as a box, tetrahedron, or octahedron.
 * It the contains routines for recomputing the cell based on cutting it
 * by a plane, which forms the key routine for the Voronoi cell computation.
 * It contains numerous routine for computing statistics about the Voronoi cell,
 * and it can output the cell in several formats.
 *
 * This class is not intended for direct use, but forms the base of the
 * VoroCell and VoroCellNeighbor classes, which extend it based on
 * whether neighboring particle ID information needs to be tracked. */
class VoroCellBase {
	public:
		/** This holds the current size of the arrays ed and nu, which
		 * hold the vertex information. If more vertices are created
		 * than can fit in this array, then it is dynamically extended
		 * using the add_memory_vertices routine. */
		int current_vertices;
		/** This holds the current maximum allowed order of a vertex,
		 * which sets the size of the mem, mep, and mec arrays. If a
		 * vertex is created with more vertices than this, the arrays
		 * are dynamically extended using the add_memory_vorder routine.
		 */
		int current_vertex_order;
		/** This sets the size of the main delete stack. */
		int current_delete_size;
		/** This sets the size of the auxiliary delete stack. */
		int current_delete2_size;
		/** This sets the total number of vertices in the current cell.
		 */
		int p;
		/** This is the index of particular point in the cell, which is
		 * used to start the tracing routines for plane intersection
		 * and cutting. These routines will work starting from any
		 * point, but it's often most efficient to start from the last
		 * point considered, since in many cases, the cell construction
		 * algorithm may consider many planes with similar vectors
		 * concurrently. */
		int up;
		/** This is a two dimensional array that holds information
		 * about the edge connections of the vertices that make up the
		 * cell. The two dimensional array is not allocated in the
		 * usual method. To account for the fact the different vertices
		 * have different orders, and thus require different amounts of
		 * storage, the elements of ed[i] point to one-dimensional
		 * arrays in the mep[] array of different sizes.
		 *
		 * More specifically, if vertex i has order m, then ed[i]
		 * points to a one-dimensional array in mep[m] that has 2*m+1
		 * entries. The first m elements hold the neighboring edges, so
		 * that the jth edge of vertex i is held in ed[i][j]. The next
		 * m elements hold a table of relations which is redundant but
		 * helps speed up the computation. It satisfies the relation
		 * ed[ed[i][j]][ed[i][m+j]]=i. The final entry holds a back
		 * pointer, so that ed[i+2*m]=i. The back pointers are used
		 * when rearranging the memory. */
		int **ed;
		/** This array holds the order of the vertices in the Voronoi
		 * cell. This array is dynamically allocated, with its current
		 * size held by current_vertices. */
		int *nu;
		/** This in an array with size 3*current_vertices for holding
		 * the positions of the vertices. */
		double *pts;

		VoroCellBase();
		virtual ~VoroCellBase();
		void init_base(double xmin,double xmax,double ymin,double ymax,double zmin,double zmax);
		void init_octahedron_base(double l);
		void init_tetrahedron_base(double x0,double y0,double z0,double x1,double y1,double z1,double x2,double y2,double z2,double x3,double y3,double z3);
		void translate(double x,double y,double z);
		double volume();
		double max_radius_squared();
		double total_edge_distance();
		double surface_area();
		void centroid(double &cx,double &cy,double &cz);
		int number_of_faces();
		int number_of_edges();
		void vertex_orders(std::vector<int> &v);
		void output_vertex_orders(FILE *fp=stdout);
		void vertices(std::vector<double> &v);
		void output_vertices(FILE *fp=stdout);
		void vertices(double x,double y,double z,std::vector<double> &v);
		void output_vertices(double x,double y,double z,FILE *fp=stdout);
		void face_areas(std::vector<double> &v);
		/** Outputs the areas of the faces.
		 * \param[in] fp the file handle to write to. */
		inline void output_face_areas(FILE *fp=stdout) {
			std::vector<double> v;face_areas(v);
			voro_print_vector(v,fp);
		}
		void face_orders(std::vector<int> &v);
		/** Outputs a list of the number of sides of each face.
		 * \param[in] fp the file handle to write to. */
		inline void output_face_orders(FILE *fp=stdout) {
			std::vector<int> v;face_orders(v);
			voro_print_vector(v,fp);
		}
		void face_perimeters(std::vector<double> &v);
		/** Outputs a list of the perimeters of each face.
		 * \param[in] fp the file handle to write to. */
		inline void output_face_perimeters(FILE *fp=stdout) {
			std::vector<double> v;face_perimeters(v);
			voro_print_vector(v,fp);
		}
		void normals(std::vector<double> &v);
		/** Outputs a list of the perimeters of each face.
		 * \param[in] fp the file handle to write to. */
		inline void output_normals(FILE *fp=stdout) {
			std::vector<double> v;normals(v);
			voro_print_positions(v,fp);
		}
		/** Outputs a custom string of information about the Voronoi
		 * cell to a file. It assumes the cell is at (0,0,0) and has a
		 * the default_radius associated with it.
		 * \param[in] format the custom format string to use.
		 * \param[in] fp the file handle to write to. */
		inline void output_custom(const char *format,FILE *fp=stdout) {output_custom(format,0,0,0,0,default_radius,fp);}
		void output_custom(const char *format,int i,double x,double y,double z,double r,FILE *fp=stdout);
		template<class vc_class>
		bool nplane(vc_class &vc,double x,double y,double z,double rsq,int p_id);
		bool plane_intersects(double x,double y,double z,double rsq);
		bool plane_intersects_guess(double x,double y,double z,double rsq);
		void face_freq_table(std::vector<int> &v);
		/** Outputs a frequency table of the number of edges on each face.
		 * \param[in] fp the file handle to write to. */
		inline void output_face_freq_table(FILE *fp=stdout) {
			std::vector<int> v;face_freq_table(v);
			voro_print_vector(v,fp);
		}
		void face_vertices(std::vector<int> &v);
		/** Outputs the indices of the vertices that make up each face.
		 * \param[in] fp the file handle to write to. */
		inline void output_face_vertices(FILE *fp=stdout) {
			std::vector<int> v;face_vertices(v);
			voro_print_face_vertices(v,fp);
		}
		inline bool plane_intersects_track(double x,double y,double z,double rsq,double g);
		void construct_relations();
		void check_relations();
		void check_duplicates();
		void print_edges();
		void draw_gnuplot(double x,double y,double z,FILE *fp=stdout);
		void draw_gnuplot(double x,double y,double z,const char* filename);
		void draw_pov(double x,double y,double z,FILE *fp=stdout);
		void draw_pov(double x,double y,double z,const char* filename);
		/** Returns a list of IDs of neighboring particles
		 * corresponding to each face.
		 * \param[out] v a reference to a vector in which to return the
		 *               results. If no neighbor information is
		 *               available, a blank vector is returned. */
		virtual void neighbors(std::vector<int> &v) {v.clear();}
		/** This is a virtual function that is overridden by a routine
		 * to print a list of IDs of neighboring particles
		 * corresponding to each face. By default, when no neighbor
		 * information is available, the routine does nothing.
		 * \param[in] fp the file handle to write to. */
		virtual void output_neighbors(FILE *fp=stdout) {}
		/** This a virtual function that is overridden by a routine to
		 * print the neighboring particle IDs for a given vertex. By
		 * default, when no neighbor information is available, the
		 * routine does nothing.
		 * \param[in] i the vertex to consider. */
		virtual void print_edges_neighbors(int i) {};
		/** This is a simple inline function for picking out the index
		 * of the next edge counterclockwise at the current vertex.
		 * \param[in] a the index of an edge of the current vertex.
		 * \param[in] p the number of the vertex.
		 * \return 0 if a=nu[p]-1, or a+1 otherwise. */
		inline int cycle_up(int a,int p) {return a==nu[p]-1?0:a+1;}
		/** This is a simple inline function for picking out the index
		 * of the next edge clockwise from the current vertex.
		 * \param[in] a the index of an edge of the current vertex.
		 * \param[in] p the number of the vertex.
		 * \return nu[p]-1 if a=0, or a-1 otherwise. */
		inline int cycle_down(int a,int p) {return a==0?nu[p]-1:a-1;}
		void reset_edges();
		bool search_edge(int l,int &m,int &k);
		template<class vc_class>
		void add_memory_vertices(vc_class &vc);
		template<class vc_class>
		void add_memory_vorder(vc_class &vc,int init_i=0);
		void add_memory_ds(int *&stackp);
		void add_memory_ds2(int *&stackp2);
	protected:
		/** This a one dimensional array that holds the current sizes
		 * of the memory allocations for them mep array.*/
		int *mem;
		/** This is a one dimensional array that holds the current
		 * number of vertices of order p that are stored in the mep[p]
		 * array. */
		int *mec;
		/** This is a two dimensional array for holding the information
		 * about the edges of the Voronoi cell. mep[p] is a
		 * one-dimensional array for holding the edge information about
		 * all vertices of order p, with each vertex holding 2*p+1
		 * integers of information. The total number of vertices held
		 * on mep[p] is stored in mem[p]. If the space runs out, the
		 * code allocates more using the add_memory() routine. */
		int **mep;
		/** This is the delete stack, used to store the vertices which
		 * are going to be deleted during the plane cutting procedure.
		 */
		int *ds,*stacke;
		/** This is the auxiliary delete stack, which has size set by
		 * current_delete2_size. */
		int *ds2,*stacke2;
		template<class vc_class>
		void check_memory_for_copy(vc_class &vc,VoroCellBase* vb);
		void copy(VoroCellBase* vb);
		template<class vc_class>
		void add_memory(vc_class &vc,int i,int *stackp);
		template<class vc_class>
		inline bool collapse_order1(vc_class &vc);
		template<class vc_class>
		inline bool collapse_order2(vc_class &vc);
		template<class vc_class>
		inline bool delete_vertex(vc_class &vc,int j,int k);
		template<class vc_class>
		inline void delete_rectify_vertex(vc_class &vc,int j);
		template<class vc_class>
		inline void add_stack(vc_class &vc,int j);
		inline void add_stack2(int j);
		template<class vc_class>
		inline bool search_for_outside_edge(vc_class &vc,int &up);
		template<class vc_class>
		inline void add_to_stack(vc_class &vc,int lp,int *&stackp2);
		template<class vc_class>
		inline bool delete_connection(vc_class &vc,int j,int k,bool hand);
		inline void normals_search(std::vector<double> &v,int i,int j,int k);
	private:
		/** This stores the current memory allocation for the marginal
		 * cases. */
		int current_marginal;
		/** This stores the total number of marginal points which are
		 * currently in the buffer. */
		int n_marg;
		/** This array contains a list of the marginal points, and also
		 * the outcomes of the marginal tests. */
		int *marg;
		/** The x coordinate of the normal vector to the test plane. */
		double px;
		/** The y coordinate of the normal vector to the test plane. */
		double py;
		/** The z coordinate of the normal vector to the test plane. */
		double pz;
		/** The magnitude of the normal vector to the test plane. */
		double prsq;
		inline int m_test(int n,double &ans);
		int check_marginal(int n,double &ans);
		friend class VoroCell;
		friend class VoroCellNeighbor;
};

/** \brief Extension of the VoroCellBase class to represent a Voronoi
 * cell without neighbor-tracking.
 *
 * This class is an extension of the VoroCellBase class that represents a single
 * Voronoi cell. It contains all of the key routines for constructing the cell
 * and computing its volume, surface area, and other statistics. It does not
 * carry out any neighbor-tracking. */
class VoroCell : public VoroCellBase {
	public:
		inline VoroCell() {}
		/** Initializes the Voronoi cell as a rectangular box.
		 * \param[in] (xmin,xmax) the minimum and maximum x coordinates.
		 * \param[in] (ymin,ymax) the minimum and maximum y coordinates.
		 * \param[in] (zmin,zmax) the minimum and maximum z coordinates. */
		inline void init(double xmin,double xmax,double ymin,double ymax,double zmin,double zmax) {
			init_base(xmin,xmax,ymin,ymax,zmin,zmax);
		}
		/** Initializes the Voronoi cell as a regular octahedron.
		 * \param[in] l the distance from the octahedron center to its
		 *              vertices. */
		inline void init_octahedron(double l) {
			init_octahedron_base(l);
		}
		/** Initializes the Voronoi cell as a tetrahedron.
		 * \param[in] (x0,y0,z0) the coordinates of the first vertex.
		 * \param[in] (x1,y1,z1) the coordinates of the second vertex.
		 * \param[in] (x2,y2,z2) the coordinates of the third vertex.
		 * \param[in] (x3,y3,z3) the coordinates of the fourth vertex. */
		inline void init_tetrahedron(double x0,double y0,double z0,double x1,double y1,double z1,double x2,double y2,double z2,double x3,double y3,double z3) {
			init_tetrahedron_base(x0,y0,z0,x1,y1,z1,x2,y2,z2,x3,y3,z3);
		}
		/** Cuts the Voronoi cell by a plane.
		 * \param[in] (x,y,z) the normal vector to the plane.
		 * \param[in] rsq the distance from the origin to the plane.
		 * \return False if the plane completely removed the cell, true
		 *         otherwise. */
		inline bool plane(double x,double y,double z,double rsq) {
			return VoroCellBase::nplane(*this,x,y,z,rsq,0);
		}
		/** Cuts the Voronoi cell by a plane.
		 * \param[in] (x,y,z) the normal vector to the plane.
		 * \return False if the plane completely removed the cell, true
		 *         otherwise. */
		inline bool plane(double x,double y,double z) {
			double rsq=x*x+y*y+z*z;
			return VoroCellBase::nplane(*this,x,y,z,rsq,0);
		}
		/** Cuts a Voronoi cell using by the plane corresponding to the
		 * bisector of a particle at (x,y,z) and the origin.
		 * \param[in] (x,y,z) the head of the vector to the neighbor
		 *                    particle.
		 * \return False if the plane completely removed the cell, true
		 *         otherwise. */
		inline bool nplane(double x,double y,double z,int p_id) {
			double rsq=x*x+y*y+z*z;
			return VoroCellBase::nplane(*this,x,y,z,rsq,p_id);
		}
		/** Cuts a Voronoi cell using by the plane corresponding to the
		 * bisector of a particle at (x,y,z) and the origin.
		 * \param[in] (x,y,z) the head of the vector to the neighbor
		 *                    particle.
		 * \param[in] rsq the distance from the origin to the plane.
		 * \param[in] p_id the neighbor ID to associate with this face.
		 * \return False if the plane completely removed the cell, true
		 *         otherwise. */
		inline bool nplane(double x,double y,double z,double rsq,int p_id) {
			return VoroCellBase::nplane(*this,x,y,z,rsq,p_id);
		}
	private:
		inline void n_add_memory_vertices(int i) {add_memory_vertices(*this);}
		inline void n_add_memory_vorder(int i) {add_memory_vorder(*this);}
		inline void n_set_pointer(int i,int j) {}
		inline void n_copy(int i,int j,int k,int l) {}
		inline void n_set(int i,int j,int k) {}
		inline void n_set_aux1(int i) {}
		inline void n_set_aux2_copy(int i,int j) {}
		inline void n_set_to_aux2(int i) {}
		inline void n_set_to_aux1(int i) {}
		inline void n_copy_aux1(int i,int j) {}
		inline void n_copy_pointer(int i,int j) {}
		inline void n_copy_aux1_shift(int i,int j) {}
		inline void n_set_grid_0(int i,int j) {}
		inline void n_set_grid_1(int i,int j,int k) {}
		inline void n_set_grid_2(int i,int j,int k) {}
		inline void n_set_grid_3(int i,int j,int k) {}
		inline void n_set_aux1_0(int i,int j) {}
		inline void n_set_aux1_1(int i,int j,int k) {}
		inline void n_set_aux1_2(int i,int j,int k) {}
		inline void n_set_aux2_0(int i,int j) {}
		inline void n_allocate(int i,int j) {}
		inline void n_allocate_aux1(int i) {}
		inline void n_switch_to_aux1(int i) {}
		inline void n_copy_to_aux1(int i,int j) {}
		inline void n_set_to_aux1_offset(int i,int j) {}
		friend class VoroCellBase;
};

/** \brief Extension of the VoroCellBase class to represent a Voronoi
 * cell with neighbor-tracking.
 *
 * This class is an extension of the VoroCellBase class that represents a single
 * Voronoi cell. It contains all of the key routines for constructing the cell
 * and computing its volume, surface area, and other statistics. It also
 * carries out neighbor-tracking, by storing the ID of the neighbor particle
 * that was used to create each face. */
class VoroCellNeighbor : public VoroCellBase {
	public:
		/** This two-dimensional array holds the neighbor information
		 * associated with each face. mneigh[p] is a one-dimensional
		 * array which holds all of the neighbor information for
		 * vertices of order p. */
		int **mneigh;
		/** This is a two-dimensional array that holds the neighbor
		 * information for each vertex. For a vertex of order n,
		 * ne[i] points to an array within mneigh[n] of length n. */
		int **ne;
		VoroCellNeighbor();
		~VoroCellNeighbor();
		void init(double xmin,double xmax,double ymin,double ymax,double zmin,double zmax);
		void init_octahedron(double l);
		void init_tetrahedron(double x0,double y0,double z0,double x1,double y1,double z1,double x2,double y2,double z2,double x3,double y3,double z3);
		/** Cuts the Voronoi cell by a plane.
		 * \param[in] (x,y,z) the normal vector to the plane.
		 * \param[in] rsq the distance from the origin to the plane.
		 * \param[in] p_id the neighbor ID to associate with this face.
		 * \return False if the plane completely removed the cell, true
		 *         otherwise. */
		inline bool plane(double x,double y,double z,double rsq,int p_id) {
			return VoroCellBase::nplane(*this,x,y,z,rsq,p_id);
		}
		/** Cuts the Voronoi cell by a plane.
		 * \param[in] (x,y,z) the normal vector to the plane.
		 * \param[in] p_id the neighbor ID to associate with this face.
		 * \return False if the plane completely removed the cell, true
		 *         otherwise. */
		inline bool plane(double x,double y,double z,int p_id) {
			double rsq=x*x+y*y+z*z;
			return VoroCellBase::nplane(*this,x,y,z,rsq,p_id);
		}
		/** Cuts a Voronoi cell using by the plane corresponding to the
		 * bisector of a particle at (x,y,z) and the origin.
		 * \param[in] (x,y,z) the head of the vector to the neighbor
		 *                    particle.
		 * \param[in] p_id the neighbor ID to associate with this face.
		 * \return False if the plane completely removed the cell, true
		 *         otherwise. */
		inline bool nplane(double x,double y,double z,int p_id) {
			double rsq=x*x+y*y+z*z;
			return VoroCellBase::nplane(*this,x,y,z,rsq,p_id);
		}
		/** Cuts a Voronoi cell using by the plane corresponding to the
		 * bisector of a particle at (x,y,z) and the origin.
		 * \param[in] (x,y,z) the head of the vector to the neighbor
		 *                    particle.
		 * \param[in] rsq the distance from the origin to the plane.
		 * \param[in] p_id the neighbor ID to associate with this face.
		 * \return False if the plane completely removed the cell, true
		 *         otherwise. */
		inline bool nplane(double x,double y,double z,double rsq,int p_id) {
			return VoroCellBase::nplane(*this,x,y,z,rsq,p_id);
		}
		virtual void neighbors(std::vector<int> &v);
		virtual void output_neighbors(FILE *fp=stdout);
		virtual void print_edges_neighbors(int i);
		void check_facets();
		void operator=(VoroCell &c);
		void operator=(VoroCellNeighbor &c);
	private:
		int **mne;
		int *ne_aux1;
		int *ne_aux2;
		inline void n_add_memory_vertices(int i);
		inline void n_add_memory_vorder(int i);
		inline void n_set_pointer(int i,int j);
		inline void n_copy(int i,int j,int k,int l);
		inline void n_set(int i,int j,int k);
		inline void n_set_grid_0(int i,int j);
		inline void n_set_grid_1(int i,int j,int k);
		inline void n_set_grid_2(int i,int j,int k);
		inline void n_set_grid_3(int i,int j,int k);
		inline void n_set_aux1_0(int i,int j);
		inline void n_set_aux1_1(int i,int j,int k);
		inline void n_set_aux1_2(int i,int j,int k);
		inline void n_set_aux2_0(int i,int j);
		inline void n_allocate(int i,int j);
		inline void n_allocate_aux1(int i);
		inline void n_switch_to_aux1(int i);
		inline void n_copy_to_aux1(int i,int j);
		inline void n_set_to_aux1(int i);
		inline void n_set_to_aux2(int i);
		inline void n_set_to_aux1_offset(int i,int j);
		inline void n_set_aux1(int i);
		inline void n_set_aux2_copy(int i,int j);
		inline void n_copy_aux1(int i,int j);
		inline void n_copy_pointer(int i,int j);
		inline void n_copy_aux1_shift(int i,int j);
		friend class VoroCellBase;
};

}

#endif
