from pptx import Presentation
from pptx.util import Inches

pptx_path = r"e:\微信download中心\信息系统综合设计课设\员工出差管理系统v2.0.1\员工出差管理系统汇报.pptx"
prs = Presentation(pptx_path)

print("=== 现有PPT内容分析 ===")
print(f"总页数: {len(prs.slides)}")
print("\n" + "="*60 + "\n")

for i, slide in enumerate(prs.slides):
    print(f"--- 第 {i+1} 页 ---")
    
    layout_name = slide.slide_layout.name
    print(f"布局类型: {layout_name}")
    
    shapes = []
    for shape in slide.shapes:
        if shape.has_text_frame:
            text = shape.text.strip()
            if text:
                shapes.append({
                    'type': 'text',
                    'name': shape.name,
                    'text': text[:100] + '...' if len(text) > 100 else text,
                    'left': shape.left,
                    'top': shape.top,
                    'width': shape.width,
                    'height': shape.height
                })
        elif shape.shape_type == 13:
            shapes.append({
                'type': 'picture',
                'name': shape.name,
                'left': shape.left,
                'top': shape.top,
                'width': shape.width,
                'height': shape.height
            })
        elif shape.shape_type == 1:
            shapes.append({
                'type': 'rectangle',
                'name': shape.name,
                'left': shape.left,
                'top': shape.top,
                'width': shape.width,
                'height': shape.height,
                'fill': shape.fill.fore_color.rgb if shape.fill.type else None
            })
        elif shape.shape_type == 2:
            shapes.append({
                'type': 'line',
                'name': shape.name,
                'left': shape.left,
                'top': shape.top
            })
    
    print(f"形状数量: {len(shapes)}")
    for shape in shapes:
        if shape['type'] == 'text':
            print(f"  [文本] {shape['text'][:50]}")
        elif shape['type'] == 'picture':
            print(f"  [图片] {shape['name']}")
        elif shape['type'] == 'rectangle':
            fill_info = f", 填充色:{shape['fill']}" if shape['fill'] else ""
            print(f"  [矩形] {shape['name']}{fill_info}")
    
    print("\n")
