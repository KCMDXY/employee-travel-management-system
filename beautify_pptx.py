from pptx import Presentation
from pptx.util import Inches, Pt, Emu
from pptx.dml.color import RGBColor
from pptx.enum.text import PP_ALIGN
from pptx.enum.shapes import MSO_SHAPE
from pptx.enum.dml import MSO_THEME_COLOR


from io import BytesIO
import requests

COLORS = {
    'bg_dark': RGBColor(15, 23, 42),
    'bg_card': RGBColor(30, 41, 59),
    'bg_card_light': RGBColor(51, 65, 85),
    'primary': RGBColor(96, 165, 250),
    'primary_dark': RGBColor(22, 119, 255),
    'secondary': RGBColor(167, 139, 250),
    'success': RGBColor(74, 222, 128),
    'warning': RGBColor(251, 146, 60),
    'danger': RGBColor(248, 113, 113),
    'text_primary': RGBColor(248, 250, 252),
    'text_secondary': RGBColor(148, 163, 184),
    'text_muted': RGBColor(100, 116, 139),
}

def set_font(run, size=18, bold=False, color=COLORS['text_primary']):
    run.font.size = Pt(size)
    run.font.bold = bold
    run.font.color.rgb = color
    run.font.name = 'Microsoft YaHei'

def add_textbox(slide, left, top, width, height, text, size=18, bold=False, 
               color=COLORS['text_primary'], align=PP_ALIGN.LEFT, wrap=True):
    txBox = slide.shapes.add_textbox(left, top, width, height)
    tf = txBox.text_frame
    tf.word_wrap = wrap
    p = tf.paragraphs[0]
    p.text = text
    p.alignment = align
    run = p.runs[0]
    set_font(run, size, bold, color)
    return txBox

def add_title(slide, title, subtitle=''):
    title_box = slide.shapes.title
    title_box.text = title
    p = title_box.text_frame.paragraphs[0]
    p.alignment = PP_ALIGN.CENTER
    run = p.runs[0]
    set_font(run, 44, True, COLORS['primary'])
    
    if subtitle:
        subtitle_box = slide.placeholders[1]
        subtitle_box.text = subtitle
        p = subtitle_box.text_frame.paragraphs[0]
        p.alignment = PP_ALIGN.CENTER
        run = p.runs[0]
        set_font(run, 20, False, COLORS['text_secondary'])

def add_gradient_bg(slide, color1=COLORS['bg_dark'], color2=COLORS['primary']):
    bg = slide.background
    fill = bg.fill
    fill.solid()
    fill.fore_color.rgb = color1

def add_shape(slide, shape_type, left, top, width, height, fill_color, line_color=None, line_width=0):
    shape = slide.shapes.add_shape(shape_type, left, top, width, height)
    fill = shape.fill
    fill.solid()
    fill.fore_color.rgb = fill_color
    
    line = shape.line
    if line_color:
        line.color.rgb = line_color
        line.width = Pt(line_width)
    else:
        line.fill.background()
    return shape

def add_card(slide, left, top, width, height, title, content, icon_color=COLORS['primary']):
    card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, left, top, width, height, COLORS['bg_card'])
    card.text_frame.word_wrap = True
    p = card.text_frame.paragraphs[0]
    run = p.add_run()
    run.text = title
    set_font(run, 20, True, icon_color)
    
    p = card.text_frame.add_paragraph()
    run = p.add_run()
    run.text = content
    set_font(run, 14, False, COLORS['text_secondary'])
    
    return card

def add_line(slide, x1, y1, x2, y2, color=COLORS['text_muted'], width=1):
    line = slide.shapes.add_line(x1, y1, x2, y2)
    line.line.color.rgb = color
    line.line.width = Pt(width)
    return line

def add_bullets(text_frame, items, size=16):
    for item in items:
        p = text_frame.add_paragraph()
        p.text = item
        p.level = 1
        run = p.runs[0]
        set_font(run, size, False, COLORS['text_secondary'])

def download_image(url):
    try:
        response = requests.get(url, timeout=10)
        return BytesIO(response.content)
    except:
        return None

def create_presentation():
    prs = Presentation()
    prs.slide_width = Inches(13.33)
    prs.slide_height = Inches(7.5)
    
    slide_layouts = {
        'blank': prs.slide_layouts[6],
        'title': prs.slide_layouts[0],
        'title_content': prs.slide_layouts[1],
        'two_content': prs.slide_layouts[3],
    }
    
    return prs, slide_layouts

def create_cover_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    bg_circle = add_shape(slide, MSO_SHAPE.OVAL, Inches(2), Inches(1), Inches(9.33), Inches(5.5), 
                          RGBColor(22, 119, 255), None, 0)
    bg_circle.fill.alpha = 0.05
    
    add_textbox(slide, Inches(1), Inches(2.5), Inches(11.33), Inches(1), 
                '员工出差管理系统', 48, True, COLORS['primary'], PP_ALIGN.CENTER)
    add_textbox(slide, Inches(1), Inches(3.8), Inches(11.33), Inches(0.5), 
                'Business Trip Management System', 20, False, COLORS['text_muted'], PP_ALIGN.CENTER)
    add_textbox(slide, Inches(1), Inches(5), Inches(11.33), Inches(0.5), 
                '信息系统综合设计课程设计汇报', 22, False, COLORS['text_secondary'], PP_ALIGN.CENTER)
    
    add_textbox(slide, Inches(1), Inches(6.5), Inches(11.33), Inches(0.5), 
                '第22小组', 16, False, COLORS['text_muted'], PP_ALIGN.CENTER)
    
    img_data = download_image('https://trae-api-cn.mchost.guru/api/ide/v1/text_to_image?prompt=modern%20business%20travel%20management%20system%20dashboard%20icon%20with%20airplane%20and%20calendar%20elements%20on%20dark%20blue%20background%20minimalist%20flat%20design&image_size=square')
    if img_data:
        slide.shapes.add_picture(img_data, Inches(5.66), Inches(0.8), width=Inches(2), height=Inches(2))

def create_table_of_contents_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '汇报目录', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    sections = [
        ('项目背景与设计目的', '01', COLORS['primary']),
        ('用户角色与功能需求', '02', COLORS['secondary']),
        ('系统架构设计', '03', COLORS['success']),
        ('数据库设计', '04', COLORS['warning']),
        ('核心功能实现', '05', COLORS['danger']),
        ('边界条件与安全防护', '06', COLORS['primary']),
        ('系统测试与总结', '07', COLORS['secondary']),
    ]
    
    for i, (title, num, color) in enumerate(sections):
        row = 1.5 + i * 0.9
        card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, Inches(2), Inches(row), Inches(9.33), Inches(0.7), 
                         COLORS['bg_card'])
        card.text_frame.word_wrap = True
        
        p = card.text_frame.paragraphs[0]
        run_num = p.add_run()
        run_num.text = f"[{num}] "
        set_font(run_num, 16, True, color)
        
        run_title = p.add_run()
        run_title.text = title
        set_font(run_title, 16, False, COLORS['text_primary'])

def create_background_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '1. 项目背景与设计目的', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    cards = [
        ('数据存储规范化', '设计符合3NF规范的关系数据库，确保数据完整性和一致性'),
        ('管理流程自动化', '实现出差任务制定、审批、执行全流程自动化管理'),
        ('信息查询便捷化', '提供多维度查询与统计分析功能，辅助决策支持'),
        ('系统安全可靠化', '完善的边界条件处理与安全防护机制'),
    ]
    
    for i, (title, desc) in enumerate(cards):
        col = i % 2
        row = i // 2
        left = Inches(1.5 + col * 5.66)
        top = Inches(1.5 + row * 2.5)
        card = add_card(slide, left, top, Inches(5), Inches(2), title, desc)

def create_user_roles_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '2. 用户角色与功能需求', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    emp_card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, Inches(1), Inches(1.5), Inches(5.66), Inches(5), 
                         COLORS['bg_card'])
    emp_card.text_frame.word_wrap = True
    
    p = emp_card.text_frame.paragraphs[0]
    run = p.add_run()
    run.text = '👤 员工端功能'
    set_font(run, 24, True, COLORS['primary'])
    
    emp_features = [
        '查询和修改个人基本信息',
        '查询出差通知',
        '提出出差申请',
        '任务确认与完成',
        '联系方式管理',
    ]
    add_bullets(emp_card.text_frame, emp_features, 16)
    
    admin_card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, Inches(6.66), Inches(1.5), Inches(5.66), Inches(5), 
                           COLORS['bg_card'])
    admin_card.text_frame.word_wrap = True
    
    p = admin_card.text_frame.paragraphs[0]
    run = p.add_run()
    run.text = '🛡️ 管理员端功能'
    set_font(run, 24, True, COLORS['success'])
    
    admin_features = [
        '员工信息管理（增删改查）',
        '部门信息管理',
        '员工批量导入（CSV）',
        '出差申请审批',
        '出差任务调度与统计',
    ]
    add_bullets(admin_card.text_frame, admin_features, 16)

def create_architecture_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '3. 系统架构设计 - MVC模式', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    layers = [
        ('View层', '负责HTML页面渲染和用户交互展示', COLORS['primary']),
        ('Controller层', '处理HTTP请求、输入验证、安全防护', COLORS['secondary']),
        ('Model层', '负责数据访问和业务逻辑处理', COLORS['success']),
        ('Database层', 'MySQL数据库持久化存储', COLORS['warning']),
    ]
    
    for i, (title, desc, color) in enumerate(layers):
        top = Inches(1.5 + i * 1.4)
        layer_box = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, Inches(2), top, Inches(9.33), Inches(1.2), 
                              COLORS['bg_card'])
        layer_box.text_frame.word_wrap = True
        
        p = layer_box.text_frame.paragraphs[0]
        run_title = p.add_run()
        run_title.text = title + '    '
        set_font(run_title, 20, True, color)
        
        run_desc = p.add_run()
        run_desc.text = desc
        set_font(run_desc, 14, False, COLORS['text_secondary'])
    


def create_database_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '4. 数据库设计 - 实体关系', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    entities = [
        ('Employee\n(员工)', ['emp_id(PK)', 'emp_name', 'emp_gender', 'dept_id(FK)', 'emp_position'], COLORS['primary']),
        ('Department\n(部门)', ['dept_id(PK)', 'dept_name', 'dept_manager'], COLORS['secondary']),
        ('TripApplication\n(出差申请)', ['app_id(PK)', 'emp_id(FK)', 'app_location', 'app_status'], COLORS['success']),
        ('TripTask\n(出差任务)', ['trip_id(PK)', 'emp_id(FK)', 'app_id(FK)', 'trip_status'], COLORS['warning']),
    ]
    
    positions = [
        (Inches(2), Inches(1.5)),
        (Inches(7.66), Inches(1.5)),
        (Inches(2), Inches(4)),
        (Inches(7.66), Inches(4)),
    ]
    
    for i, (title, fields, color) in enumerate(entities):
        left, top = positions[i]
        box = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, left, top, Inches(5), Inches(2), COLORS['bg_card'])
        box.text_frame.word_wrap = True
        
        p = box.text_frame.paragraphs[0]
        run_title = p.add_run()
        run_title.text = title
        set_font(run_title, 16, True, color)
        
        for field in fields:
            p = box.text_frame.add_paragraph()
            run_field = p.add_run()
            run_field.text = field
            set_font(run_field, 12, False, COLORS['text_secondary'])
    
def create_features_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '5. 核心功能模块', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    features = [
        ('员工管理', '员工信息增删改查、部门分配、批量导入', '👥'),
        ('出差申请', '员工提交出差申请、查看申请状态', '✈️'),
        ('审批流程', '管理员审批申请、自动创建任务', '✅'),
        ('任务管理', '任务分配、确认、完成状态追踪', '📋'),
        ('统计分析', '出差数据统计、报表展示', '📊'),
        ('安全防护', 'SQL注入防护、XSS防护、输入验证', '🔒'),
    ]
    
    for i, (title, desc, icon) in enumerate(features):
        col = i % 3
        row = i // 3
        left = Inches(1 + col * 4)
        top = Inches(1.5 + row * 2.5)
        
        card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, left, top, Inches(3.66), Inches(2.2), COLORS['bg_card'])
        card.text_frame.word_wrap = True
        
        p = card.text_frame.paragraphs[0]
        run_icon = p.add_run()
        run_icon.text = icon + ' '
        set_font(run_icon, 24, True, COLORS['primary'])
        
        run_title = p.add_run()
        run_title.text = title
        set_font(run_title, 18, True, COLORS['text_primary'])
        
        p = card.text_frame.add_paragraph()
        run_desc = p.add_run()
        run_desc.text = desc
        set_font(run_desc, 12, False, COLORS['text_secondary'])

def create_security_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '6. 边界条件与安全防护体系', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    security_layers = [
        ('输入验证', '工号/邮箱/手机号/身份证格式校验', COLORS['primary']),
        ('SQL注入防护', 'escapeSQL转义、表名字段白名单', COLORS['secondary']),
        ('XSS防护', 'escapeHTML转义、View层输出过滤', COLORS['success']),
        ('CSV安全导入', '文件大小限制、公式注入防护', COLORS['warning']),
        ('数据库连接增强', '自动重连、执行重试、超时设置', COLORS['danger']),
        ('日志系统', '分级日志、控制台+文件双输出', COLORS['primary']),
    ]
    
    center_x = Inches(6.66)
    center_y = Inches(4)
    
    center_circle = add_shape(slide, MSO_SHAPE.OVAL, center_x - Inches(1.5), center_y - Inches(1.5), 
                              Inches(3), Inches(3), COLORS['bg_card'])
    center_circle.text_frame.word_wrap = True
    p = center_circle.text_frame.paragraphs[0]
    p.alignment = PP_ALIGN.CENTER
    run = p.add_run()
    run.text = '安全防护\n体系'
    set_font(run, 20, True, COLORS['danger'])
    
    for i, (title, desc, color) in enumerate(security_layers):
        angle = (i / 6) * 360
        radius_x = Inches(4)
        radius_y = Inches(2.5)
        import math
        x = center_x.emu + radius_x.emu * math.cos(math.radians(angle - 90)) - Inches(2).emu
        y = center_y.emu + radius_y.emu * math.sin(math.radians(angle - 90)) - Inches(1).emu
        
        card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, x, y, Inches(4), Inches(2), COLORS['bg_card'])
        card.text_frame.word_wrap = True
        
        p = card.text_frame.paragraphs[0]
        run_title = p.add_run()
        run_title.text = title
        set_font(run_title, 16, True, color)
        
        p = card.text_frame.add_paragraph()
        run_desc = p.add_run()
        run_desc.text = desc
        set_font(run_desc, 12, False, COLORS['text_secondary'])

def create_test_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '7. 系统测试结果', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    stats = [
        ('测试用例总数', '166', '个'),
        ('通过用例数', '157', '个'),
        ('通过率', '94.6', '%'),
        ('功能正确性', '100', '%'),
    ]
    
    for i, (label, value, unit) in enumerate(stats):
        col = i % 2
        row = i // 2
        left = Inches(2 + col * 4.66)
        top = Inches(1.5 + row * 2.5)
        
        card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, left, top, Inches(4.33), Inches(2), COLORS['bg_card'])
        card.text_frame.word_wrap = True
        
        p = card.text_frame.paragraphs[0]
        run_label = p.add_run()
        run_label.text = label + '\n'
        set_font(run_label, 14, False, COLORS['text_secondary'])
        
        run_value = p.add_run()
        run_value.text = value
        set_font(run_value, 36, True, COLORS['success'])
        
        run_unit = p.add_run()
        run_unit.text = unit
        set_font(run_unit, 16, False, COLORS['text_muted'])
    
    test_types = [
        ('SQL注入防护', '4个用例全部通过'),
        ('XSS防护', '3个用例全部通过'),
        ('输入验证', '8个用例全部通过'),
        ('CSV安全导入', '5个用例全部通过'),
    ]
    
    for i, (type_name, result) in enumerate(test_types):
        add_textbox(slide, Inches(1.5), Inches(6.2 + i * 0.25), Inches(5), Inches(0.25), 
                    f'✓ {type_name}: {result}', 12, False, COLORS['text_muted'])

def create_summary_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '8. 总结与展望', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    achievements = [
        '✓ 采用MVC架构，代码结构清晰',
        '✓ 触发器实现审批到任务的自动化流程',
        '✓ 完善的安全防护体系（SQL注入、XSS防护）',
        '✓ 响应式前端设计，交互体验良好',
        '✓ CSV批量导入功能，提升管理效率',
    ]
    
    for i, item in enumerate(achievements):
        add_textbox(slide, Inches(2), Inches(1.5 + i * 0.5), Inches(9.33), Inches(0.5), 
                    item, 18, False, COLORS['success'])
    
    improvements = [
        '🔄 添加登录认证功能',
        '🔄 优化查询性能（索引、分页）',
        '🔄 增加数据导出功能（Excel/PDF）',
        '🔄 移动端适配',
    ]
    
    for i, item in enumerate(improvements):
        add_textbox(slide, Inches(2), Inches(4.5 + i * 0.5), Inches(9.33), Inches(0.5), 
                    item, 18, False, COLORS['warning'])

def create_thanks_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(2.5), Inches(11.33), Inches(1), 
                '谢谢观看！', 48, True, COLORS['primary'], PP_ALIGN.CENTER)
    add_textbox(slide, Inches(1), Inches(4), Inches(11.33), Inches(0.5), 
                '员工出差管理系统', 24, False, COLORS['text_secondary'], PP_ALIGN.CENTER)
    add_textbox(slide, Inches(1), Inches(5), Inches(11.33), Inches(0.5), 
                '第22小组', 20, False, COLORS['text_muted'], PP_ALIGN.CENTER)
    
    img_data = download_image('https://trae-api-cn.mchost.guru/api/ide/v1/text_to_image?prompt=thank%20you%20presentation%20slide%20with%20elegant%20minimalist%20design%20dark%20blue%20background%20with%20gradient%20and%20abstract%20shapes&image_size=landscape_16_9')
    if img_data:
        slide.shapes.add_picture(img_data, Inches(1), Inches(5.5), width=Inches(11.33), height=Inches(1.5))

def main():
    prs, layouts = create_presentation()
    
    create_cover_slide(prs, layouts)
    create_table_of_contents_slide(prs, layouts)
    create_background_slide(prs, layouts)
    create_user_roles_slide(prs, layouts)
    create_architecture_slide(prs, layouts)
    create_database_slide(prs, layouts)
    create_features_slide(prs, layouts)
    create_security_slide(prs, layouts)
    create_test_slide(prs, layouts)
    create_summary_slide(prs, layouts)
    create_thanks_slide(prs, layouts)
    
    output_path = r"e:\微信download中心\信息系统综合设计课设\员工出差管理系统v2.0.1\员工出差管理系统汇报_美化版.pptx"
    prs.save(output_path)
    print(f"PPT美化完成！已保存到: {output_path}")

if __name__ == '__main__':
    main()
