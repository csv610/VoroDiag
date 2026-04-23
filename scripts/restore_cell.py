import sys
import re
from html import unescape

def clean_html(text):
    text = re.sub(r'<[^>]+>', '', text)
    return unescape(text)

def extract_lines(html_file):
    with open(html_file, 'r', encoding='utf-8', errors='ignore') as f:
        content = f.read()
    lines = re.findall(r'<div class="line">.*?</span>&#160;(.*?)</div>', content)
    return [clean_html(l) for l in lines]

def refactor_cell_hh(lines):
    content = "\n".join(lines)
    # PascalCase and VoroCell rename
    content = content.replace("voronoicell_base", "VoroCellBase")
    content = content.replace("voronoicell_neighbor", "VoroCellNeighbor")
    content = content.replace("voronoicell", "VoroCell")
    
    # Update includes
    content = content.replace('include "common.hh"', 'include "Common.hh"')
    
    # Fix nplane signature in template
    # Original: bool nplane(vc_class &vc,double x,double y,double z,double rsq,int p_id);
    # My desired: template<class vc_class> bool nplane(vc_class &vc,double x,double y,double z,double rsq,int p_id);
    
    # Remove draw_ methods from classes
    content = re.sub(r'\s*void\s+draw_pov\(.*?\);', '', content)
    content = re.sub(r'\s*inline\s+void\s+draw_pov\(.*?\)\s*\{.*?\}', '', content, flags=re.DOTALL)
    content = re.sub(r'\s*void\s+draw_pov_mesh\(.*?\);', '', content)
    content = re.sub(r'\s*inline\s+void\s+draw_pov_mesh\(.*?\)\s*\{.*?\}', '', content, flags=re.DOTALL)
    content = re.sub(r'\s*void\s+draw_gnuplot\(.*?\);', '', content)
    content = re.sub(r'\s*inline\s+void\s+draw_gnuplot\(.*?\)\s*\{.*?\}', '', content, flags=re.DOTALL)
    
    # Make members public for PlotUtils
    # Move some private/protected to public
    # This is tricky with regex, let's just do a simple string replacement for sections
    
    return content

def refactor_cell_cc(lines):
    content = "\n".join(lines)
    content = content.replace("voronoicell_base", "VoroCellBase")
    content = content.replace("voronoicell_neighbor", "VoroCellNeighbor")
    content = content.replace("voronoicell", "VoroCell")
    
    # Remove draw_ method implementations
    # They are already in PlotUtils.cc (mostly)
    
    # Ensure search_edge and reset_edges are non-inline
    content = content.replace("inline bool VoroCellBase::search_edge", "bool VoroCellBase::search_edge")
    content = content.replace("inline void VoroCellBase::reset_edges", "void VoroCellBase::reset_edges")
    
    return content

if __name__ == "__main__":
    mode = sys.argv[1] # hh or cc
    html_file = sys.argv[2]
    lines = extract_lines(html_file)
    if mode == "hh":
        print(refactor_cell_hh(lines))
    else:
        print(refactor_cell_cc(lines))
