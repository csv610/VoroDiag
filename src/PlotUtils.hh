#ifndef VOROPP_PLOT_UTILS_HH
#define VOROPP_PLOT_UTILS_HH

#include <cstdio>
#include "config.hh"
#include "Common.hh"
#include "VoroCell.hh"
#include "CLoops.hh"

namespace voro {

class ContainerBase;
class Container;
class ContainerPoly;

/** \brief A class containing plotting and drawing utilities. */
class PlotUtils {
	public:
		// Domain drawing
		static void draw_domain_gnuplot(ContainerBase &con,FILE *fp=stdout);
		static void draw_domain_pov(ContainerBase &con,FILE *fp=stdout);
		static void draw_domain_gnuplot(ContainerBase &con, const char* filename);
		static void draw_domain_pov(ContainerBase &con, const char* filename);

		// Cell drawing
		static void draw_cells_gnuplot(VoroCellBase &c, double x, double y, double z, FILE *fp=stdout);
		static void draw_cells_pov(VoroCellBase &c, double x, double y, double z, FILE *fp=stdout);
		static void draw_cells_pov_mesh(VoroCellBase &c, double x, double y, double z, FILE *fp=stdout);
		static void draw_cells_gnuplot(VoroCellBase &c, double x, double y, double z, const char* filename);
		static void draw_cells_pov(VoroCellBase &c, double x, double y, double z, const char* filename);
		static void draw_cells_pov_mesh(VoroCellBase &c, double x, double y, double z, const char* filename);

		// Particle drawing template methods
		template<class c_class, class l_class>
		static void draw_particles(c_class &con, l_class &vl, FILE *fp) {
			if(vl.start()) do {
				double *pp=con.p[vl.ijk]+con.ps*vl.q;
				if (con.ps == 3) {
					fprintf(fp,"%d %g %g %g\n",con.id[vl.ijk][vl.q],*pp,pp[1],pp[2]);
				} else {
					fprintf(fp,"%d %g %g %g %g\n",con.id[vl.ijk][vl.q],*pp,pp[1],pp[2],pp[3]);
				}
			} while(vl.inc());
		}

		template<class c_class, class l_class>
		static void draw_particles(c_class &con, l_class &vl, const char* filename) {
			FILE *fp = safe_fopen(filename, "w");
			draw_particles(con, vl, fp);
			fclose(fp);
		}

		template<class c_class, class l_class>
		static void draw_particles_pov(c_class &con, l_class &vl, FILE *fp) {
			if(vl.start()) do {
				double *pp=con.p[vl.ijk]+con.ps*vl.q;
				fprintf(fp,"// id %d\n",con.id[vl.ijk][vl.q]);
				if (con.ps == 3) {
					fprintf(fp,"sphere{<%g,%g,%g>,s}\n",*pp,pp[1],pp[2]);
				} else {
					fprintf(fp,"sphere{<%g,%g,%g>,%g}\n",*pp,pp[1],pp[2],pp[3]);
				}
			} while(vl.inc());
		}

		template<class c_class, class l_class>
		static void draw_particles_pov(c_class &con, l_class &vl, const char* filename) {
			FILE *fp = safe_fopen(filename, "w");
			draw_particles_pov(con, vl, fp);
			fclose(fp);
		}

		// Container cell drawing template methods
		template<class c_class, class l_class>
		static void draw_cells_gnuplot(c_class &con, l_class &vl, FILE *fp) {
			VoroCell c;
			if(vl.start()) do {
				if(con.compute_cell(c,vl)) {
					double *pp=con.p[vl.ijk]+con.ps*vl.q;
					draw_cells_gnuplot(c,*pp,pp[1],pp[2],fp);
				}
			} while(vl.inc());
		}

		template<class c_class, class l_class>
		static void draw_cells_gnuplot(c_class &con, l_class &vl, const char* filename) {
			FILE *fp = safe_fopen(filename, "w");
			draw_cells_gnuplot(con, vl, fp);
			fclose(fp);
		}

		template<class c_class, class l_class>
		static void draw_cells_pov(c_class &con, l_class &vl, FILE *fp) {
			VoroCell c;
			if(vl.start()) do {
				if(con.compute_cell(c,vl)) {
					fprintf(fp,"// cell %d\n",con.id[vl.ijk][vl.q]);
					double *pp=con.p[vl.ijk]+con.ps*vl.q;
					draw_cells_pov(c,*pp,pp[1],pp[2],fp);
				}
			} while(vl.inc());
		}

		template<class c_class, class l_class>
		static void draw_cells_pov(c_class &con, l_class &vl, const char* filename) {
			FILE *fp = safe_fopen(filename, "w");
			draw_cells_pov(con, vl, fp);
			fclose(fp);
		}

		// Convenience overloads for full Container and ContainerPoly plotting
		static void draw_particles(Container &con, const char* filename);
		static void draw_particles_pov(Container &con, const char* filename);
		static void draw_cells_gnuplot(Container &con, const char* filename);
		static void draw_cells_pov(Container &con, const char* filename);

		static void draw_particles(ContainerPoly &con, const char* filename);
		static void draw_particles_pov(ContainerPoly &con, const char* filename);
		static void draw_cells_gnuplot(ContainerPoly &con, const char* filename);
		static void draw_cells_pov(ContainerPoly &con, const char* filename);
};

}

#endif
