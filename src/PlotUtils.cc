#include "PlotUtils.hh"
#include "Container.hh"
#include <cstring>

namespace voro {

/** Draws an outline of the domain in gnuplot format.
 * \param[in] con the Container to draw.
 * \param[in] fp the file handle to write to. */
void PlotUtils::draw_domain_gnuplot(ContainerBase &con,FILE *fp) {
	fprintf(fp,"%g %g %g\n%g %g %g\n%g %g %g\n%g %g %g\n",con.ax,con.ay,con.az,con.bx,con.ay,con.az,con.bx,con.by,con.az,con.ax,con.by,con.az);
	fprintf(fp,"%g %g %g\n%g %g %g\n%g %g %g\n%g %g %g\n",con.ax,con.by,con.bz,con.bx,con.by,con.bz,con.bx,con.ay,con.bz,con.ax,con.ay,con.bz);
	fprintf(fp,"%g %g %g\n\n%g %g %g\n%g %g %g\n\n",con.ax,con.by,con.bz,con.ax,con.ay,con.az,con.ax,con.ay,con.bz);
	fprintf(fp,"%g %g %g\n%g %g %g\n\n%g %g %g\n%g %g %g\n\n",con.bx,con.ay,con.az,con.bx,con.ay,con.bz,con.bx,con.by,con.az,con.bx,con.by,con.bz);
}

/** Draws an outline of the domain in POV-Ray format.
 * \param[in] con the Container to draw.
 * \param[in] fp the file handle to write to. */
void PlotUtils::draw_domain_pov(ContainerBase &con,FILE *fp) {
	fprintf(fp,"cylinder{<%g,%g,%g>,<%g,%g,%g>,rr}\n"
		   "cylinder{<%g,%g,%g>,<%g,%g,%g>,rr}\n",con.ax,con.ay,con.az,con.bx,con.ay,con.az,con.ax,con.by,con.az,con.bx,con.by,con.az);
	fprintf(fp,"cylinder{<%g,%g,%g>,<%g,%g,%g>,rr}\n"
		   "cylinder{<%g,%g,%g>,<%g,%g,%g>,rr}\n",con.ax,con.by,con.bz,con.bx,con.by,con.bz,con.ax,con.ay,con.bz,con.bx,con.ay,con.bz);
	fprintf(fp,"cylinder{<%g,%g,%g>,<%g,%g,%g>,rr}\n"
		   "cylinder{<%g,%g,%g>,<%g,%g,%g>,rr}\n",con.ax,con.ay,con.az,con.ax,con.by,con.az,con.bx,con.ay,con.az,con.bx,con.by,con.az);
	fprintf(fp,"cylinder{<%g,%g,%g>,<%g,%g,%g>,rr}\n"
		   "cylinder{<%g,%g,%g>,<%g,%g,%g>,rr}\n",con.bx,con.ay,con.bz,con.bx,con.by,con.bz,con.ax,con.ay,con.bz,con.ax,con.by,con.bz);
	fprintf(fp,"cylinder{<%g,%g,%g>,<%g,%g,%g>,rr}\n"
		   "cylinder{<%g,%g,%g>,<%g,%g,%g>,rr}\n",con.ax,con.ay,con.az,con.ax,con.ay,con.bz,con.bx,con.ay,con.az,con.bx,con.ay,con.bz);
	fprintf(fp,"cylinder{<%g,%g,%g>,<%g,%g,%g>,rr}\n"
		   "cylinder{<%g,%g,%g>,<%g,%g,%g>,rr}\n",con.bx,con.by,con.az,con.bx,con.by,con.bz,con.ax,con.by,con.az,con.ax,con.by,con.bz);
	fprintf(fp,"sphere{<%g,%g,%g>,rr}\nsphere{<%g,%g,%g>,rr}\n"
		   "sphere{<%g,%g,%g>,rr}\nsphere{<%g,%g,%g>,rr}\n",con.ax,con.ay,con.az,con.bx,con.ay,con.az,con.ax,con.by,con.az,con.bx,con.by,con.az);
	fprintf(fp,"sphere{<%g,%g,%g>,rr}\nsphere{<%g,%g,%g>,rr}\n"
		   "sphere{<%g,%g,%g>,rr}\nsphere{<%g,%g,%g>,rr}\n",con.ax,con.by,con.bz,con.bx,con.by,con.bz,con.ax,con.ay,con.bz,con.bx,con.ay,con.bz);
}

void PlotUtils::draw_domain_gnuplot(ContainerBase &con, const char* filename) {
	FILE *fp = safe_fopen(filename, "w");
	draw_domain_gnuplot(con, fp);
	fclose(fp);
}

void PlotUtils::draw_domain_pov(ContainerBase &con, const char* filename) {
	FILE *fp = safe_fopen(filename, "w");
	draw_domain_pov(con, fp);
	fclose(fp);
}

// Container overloads
void PlotUtils::draw_particles(Container &con, const char* filename) {
	CLoopAll vl(con);
	draw_particles(con, vl, filename);
}
void PlotUtils::draw_particles_pov(Container &con, const char* filename) {
	CLoopAll vl(con);
	draw_particles_pov(con, vl, filename);
}
void PlotUtils::draw_cells_gnuplot(Container &con, const char* filename) {
	CLoopAll vl(con);
	draw_cells_gnuplot(con, vl, filename);
}
void PlotUtils::draw_cells_pov(Container &con, const char* filename) {
	CLoopAll vl(con);
	draw_cells_pov(con, vl, filename);
}

// ContainerPoly overloads
void PlotUtils::draw_particles(ContainerPoly &con, const char* filename) {
	CLoopAll vl(con);
	draw_particles(con, vl, filename);
}
void PlotUtils::draw_particles_pov(ContainerPoly &con, const char* filename) {
	CLoopAll vl(con);
	draw_particles_pov(con, vl, filename);
}
void PlotUtils::draw_cells_gnuplot(ContainerPoly &con, const char* filename) {
	CLoopAll vl(con);
	draw_cells_gnuplot(con, vl, filename);
}
void PlotUtils::draw_cells_pov(ContainerPoly &con, const char* filename) {
	CLoopAll vl(con);
	draw_cells_pov(con, vl, filename);
}

/** Outputs the edges of the Voronoi cell in POV-Ray format to an open file
 * stream, displacing the cell by given vector.
 * \param[in] c the Voronoi cell to draw.
 * \param[in] (x,y,z) a displacement vector to be added to the cell's position.
 * \param[in] fp a file handle to write to. */
void PlotUtils::draw_cells_pov(VoroCellBase &c,double x,double y,double z,FILE* fp) {
	int i,j,k;double *ptsp=c.pts,*pt2;
	char posbuf1[128],posbuf2[128];
	for(i=0;i<c.p;i++,ptsp+=3) {
		snprintf(posbuf1,128,"%g,%g,%g",x+*ptsp*0.5,y+ptsp[1]*0.5,z+ptsp[2]*0.5);
		fprintf(fp,"sphere{<%s>,r}\n",posbuf1);
		for(j=0;j<c.nu[i];j++) {
			k=c.ed[i][j];
			if(k<i) {
				pt2=c.pts+3*k;
				snprintf(posbuf2,128,"%g,%g,%g",x+*pt2*0.5,y+0.5*pt2[1],z+0.5*pt2[2]);
				if(std::strcmp(posbuf1,posbuf2)!=0) fprintf(fp,"cylinder{<%s>,<%s>,r}\n",posbuf1,posbuf2);
			}
		}
	}
}

/** Outputs the edges of the Voronoi cell in gnuplot format to an output stream.
 * \param[in] c the Voronoi cell to draw.
 * \param[in] (x,y,z) a displacement vector to be added to the cell's position.
 * \param[in] fp a file handle to write to. */
void PlotUtils::draw_cells_gnuplot(VoroCellBase &c,double x,double y,double z,FILE *fp) {
	int i,j,k,l,m;
	for(i=1;i<c.p;i++) for(j=0;j<c.nu[i];j++) {
		k=c.ed[i][j];
		if(k>=0) {
			fprintf(fp,"%g %g %g\n",x+0.5*c.pts[3*i],y+0.5*c.pts[3*i+1],z+0.5*c.pts[3*i+2]);
			l=i;m=j;
			do {
				c.ed[k][c.ed[l][c.nu[l]+m]]=-1-l;
				c.ed[l][m]=-1-k;
				l=k;
				fprintf(fp,"%g %g %g\n",x+0.5*c.pts[3*k],y+0.5*c.pts[3*k+1],z+0.5*c.pts[3*k+2]);
			} while (c.search_edge(l,m,k));
			fputs("\n\n",fp);
		}
	}
	c.reset_edges();
}

/** Outputs the Voronoi cell in the POV mesh2 format.
 * \param[in] c the Voronoi cell to draw.
 * \param[in] (x,y,z) a displacement vector to be added to the cell's position.
 * \param[in] fp a file handle to write to. */
void PlotUtils::draw_cells_pov_mesh(VoroCellBase &c,double x,double y,double z,FILE *fp) {
	int i,j,k,l,m,n;
	double *ptsp=c.pts;
	fprintf(fp,"mesh2 {\nvertex_vectors {\n%d\n",c.p);
	for(i=0;i<c.p;i++,ptsp+=3) fprintf(fp,",<%g,%g,%g>\n",x+*ptsp*0.5,y+ptsp[1]*0.5,z+ptsp[2]*0.5);
	fprintf(fp,"}\nface_indices {\n%d\n",(c.p-2)<<1);
	for(i=1;i<c.p;i++) for(j=0;j<c.nu[i];j++) {
		k=c.ed[i][j];
		if(k>=0) {
			c.ed[i][j]=-1-k;
			l=c.cycle_up(c.ed[i][c.nu[i]+j],k);
			m=c.ed[k][l];c.ed[k][l]=-1-m;
			while(m!=i) {
				n=c.cycle_up(c.ed[k][c.nu[k]+l],m);
				fprintf(fp,",<%d,%d,%d>\n",i,k,m);
				k=m;l=n;
				m=c.ed[k][l];c.ed[k][l]=-1-m;
			}
		}
	}
	fputs("}\ninside_vector <0,0,1>\n}\n",fp);
	c.reset_edges();
}

void PlotUtils::draw_cells_gnuplot(VoroCellBase &c, double x, double y, double z, const char* filename) {
	FILE *fp = safe_fopen(filename, "w");
	draw_cells_gnuplot(c, x, y, z, fp);
	fclose(fp);
}

void PlotUtils::draw_cells_pov(VoroCellBase &c, double x, double y, double z, const char* filename) {
	FILE *fp = safe_fopen(filename, "w");
	draw_cells_pov(c, x, y, z, fp);
	fclose(fp);
}

void PlotUtils::draw_cells_pov_mesh(VoroCellBase &c, double x, double y, double z, const char* filename) {
	FILE *fp = safe_fopen(filename, "w");
	draw_cells_pov_mesh(c, x, y, z, fp);
	fclose(fp);
}

void VoroCellBase::draw_gnuplot(double x,double y,double z,FILE *fp) {PlotUtils::draw_cells_gnuplot(*this,x,y,z,fp);}
void VoroCellBase::draw_gnuplot(double x,double y,double z,const char* filename) {PlotUtils::draw_cells_gnuplot(*this,x,y,z,filename);}
void VoroCellBase::draw_pov(double x,double y,double z,FILE *fp) {PlotUtils::draw_cells_pov(*this,x,y,z,fp);}
void VoroCellBase::draw_pov(double x,double y,double z,const char* filename) {PlotUtils::draw_cells_pov(*this,x,y,z,filename);}

}
