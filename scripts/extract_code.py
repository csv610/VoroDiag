import sys
import re
from html import unescape

def extract_code(html_file):
    with open(html_file, 'r', encoding='utf-8', errors='ignore') as f:
        content = f.read()
    
    # Extract each line using a more flexible regex
    # The structure is: <div class="line"><a name="l\d+"></a><span class="lineno">\s*\d+</span>&#160;(.*?)</div>
    lines = re.findall(r'<div class="line">.*?</span>&#160;(.*?)</div>', content)
    
    clean_lines = []
    for line in lines:
        # Remove all HTML tags
        clean_line = re.sub(r'<[^>]+>', '', line)
        # Unescape HTML entities
        clean_line = unescape(clean_line)
        clean_lines.append(clean_line)
    
    return "\n".join(clean_lines)

if __name__ == "__main__":
    code = extract_code(sys.argv[1])
    if code:
        print(code)
