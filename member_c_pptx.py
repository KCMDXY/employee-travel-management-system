from pptx import Presentation
from pptx.util import Inches, Pt
from pptx.dml.color import RGBColor
from pptx.enum.text import PP_ALIGN
from pptx.enum.shapes import MSO_SHAPE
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

def add_gradient_bg(slide):
    bg = slide.background
    fill = bg.fill
    fill.solid()
    fill.fore_color.rgb = COLORS['bg_dark']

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

def create_member_c_cover(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(2), Inches(11.33), Inches(0.8), 
                '成员 C 负责部分汇报', 44, True, COLORS['primary'], PP_ALIGN.CENTER)
    add_textbox(slide, Inches(1), Inches(3), Inches(11.33), Inches(0.5), 
                '孔诚明 | 学号：2309060323', 24, False, COLORS['text_secondary'], PP_ALIGN.CENTER)
    add_textbox(slide, Inches(1), Inches(4), Inches(11.33), Inches(0.5), 
                '工作量占比：34%', 20, False, COLORS['text_muted'], PP_ALIGN.CENTER)
    
    sections = ['管理员端高级功能', '可视化统计模块', '系统集成']
    for i, section in enumerate(sections):
        add_textbox(slide, Inches(2 + i * 3.11), Inches(5.5), Inches(3), Inches(0.5), 
                    f'🎯 {section}', 16, False, COLORS['secondary'], PP_ALIGN.CENTER)

def create_outline_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '汇报内容', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    items = [
        ('1. 出差申请审批', '审批流程设计与实现'),
        ('2. 出差任务管理', '任务制定、指派与状态追踪'),
        ('3. 高级查询功能', '精确查询与模糊查询'),
        ('4. 统计分析模块', '数据统计与可视化展示'),
        ('5. 可视化开发', '柱状图、饼图设计'),
        ('6. 系统集成', '路由配置与项目文档'),
    ]
    
    for i, (title, desc) in enumerate(items):
        card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, Inches(2), Inches(1.5 + i * 0.9), 
                         Inches(9.33), Inches(0.7), COLORS['bg_card'])
        card.text_frame.word_wrap = True
        
        p = card.text_frame.paragraphs[0]
        run_title = p.add_run()
        run_title.text = title + '    '
        set_font(run_title, 16, True, COLORS['primary'])
        
        run_desc = p.add_run()
        run_desc.text = desc
        set_font(run_desc, 14, False, COLORS['text_secondary'])

def create_approval_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '1. 出差申请审批', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    flow_steps = [
        ('待审批', '员工提交出差申请后，进入审批队列', '⏳'),
        ('已批准', '审批通过，自动创建出差任务', '✅'),
        ('已驳回', '审批不通过，返回修改', '❌'),
    ]
    
    for i, (status, desc, icon) in enumerate(flow_steps):
        left = Inches(1.5 + i * 3.66)
        card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, left, Inches(1.5), Inches(3.33), Inches(2.5), 
                         COLORS['bg_card'])
        card.text_frame.word_wrap = True
        
        p = card.text_frame.paragraphs[0]
        run_icon = p.add_run()
        run_icon.text = icon + '\n'
        set_font(run_icon, 32, True, COLORS['warning'] if i == 0 else (COLORS['success'] if i == 1 else COLORS['danger']))
        
        run_title = p.add_run()
        run_title.text = status
        set_font(run_title, 20, True, COLORS['text_primary'])
        
        p = card.text_frame.add_paragraph()
        run_desc = p.add_run()
        run_desc.text = desc
        set_font(run_desc, 12, False, COLORS['text_secondary'])
    
    features = [
        '审批意见填写',
        '批量审批支持',
        '审批历史记录',
        '审批状态实时更新',
    ]
    
    feature_card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, Inches(2), Inches(4.5), Inches(9.33), Inches(1.8), COLORS['bg_card'])
    feature_card.text_frame.word_wrap = True
    
    p = feature_card.text_frame.paragraphs[0]
    run = p.add_run()
    run.text = '核心功能特性：'
    set_font(run, 16, True, COLORS['secondary'])
    
    add_bullets(feature_card.text_frame, features, 14)

def create_task_management_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '2. 出差任务管理', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    status_cards = [
        ('待确认', '任务已创建，等待员工确认', COLORS['warning']),
        ('进行中', '员工已确认，出差进行中', COLORS['primary']),
        ('已完成', '出差任务已完成', COLORS['success']),
    ]
    
    for i, (status, desc, color) in enumerate(status_cards):
        left = Inches(1.5 + i * 3.66)
        card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, left, Inches(1.5), Inches(3.33), Inches(2.2), 
                         COLORS['bg_card'])
        card.text_frame.word_wrap = True
        
        p = card.text_frame.paragraphs[0]
        run = p.add_run()
        run.text = status
        set_font(run, 22, True, color)
        
        p = card.text_frame.add_paragraph()
        run = p.add_run()
        run.text = desc
        set_font(run, 13, False, COLORS['text_secondary'])
    
    management_features = [
        '任务制定与编辑',
        '任务指派（选择出差员工）',
        '任务状态实时追踪',
        '任务详情查看',
        '任务通知自动发送',
    ]
    
    feature_card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, Inches(2), Inches(4.2), Inches(9.33), Inches(2.2), COLORS['bg_card'])
    feature_card.text_frame.word_wrap = True
    
    p = feature_card.text_frame.paragraphs[0]
    run = p.add_run()
    run.text = '任务管理功能：'
    set_font(run, 16, True, COLORS['secondary'])
    
    add_bullets(feature_card.text_frame, management_features, 14)

def create_advanced_query_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '3. 高级查询功能', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    query_types = [
        ('精确查询', '根据工号、部门编号等精确匹配', '🎯'),
        ('模糊查询', '根据姓名、职位等模糊匹配', '🔍'),
    ]
    
    for i, (qtype, desc, icon) in enumerate(query_types):
        left = Inches(2 + i * 4.66)
        card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, left, Inches(1.5), Inches(4.66), Inches(2.5), 
                         COLORS['bg_card'])
        card.text_frame.word_wrap = True
        
        p = card.text_frame.paragraphs[0]
        run_icon = p.add_run()
        run_icon.text = icon + ' '
        set_font(run_icon, 28, True, COLORS['primary'])
        
        run_title = p.add_run()
        run_title.text = qtype
        set_font(run_title, 22, True, COLORS['text_primary'])
        
        p = card.text_frame.add_paragraph()
        run_desc = p.add_run()
        run_desc.text = desc
        set_font(run_desc, 14, False, COLORS['text_secondary'])
    
    query_fields = [
        ('员工查询', '工号、姓名、部门、职位'),
        ('出差查询', '出差地点、时间范围、状态'),
        ('部门查询', '部门编号、部门名称'),
    ]
    
    for i, (category, fields) in enumerate(query_fields):
        add_textbox(slide, Inches(2), Inches(4.5 + i * 0.5), Inches(9.33), Inches(0.5), 
                    f'📋 {category}: {fields}', 16, False, COLORS['text_secondary'])

def create_statistics_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '4. 统计分析模块', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    stats_items = [
        ('部门员工数量', '按部门统计员工人数分布', '👥'),
        ('员工出差次数', '统计每位员工的出差频次', '✈️'),
        ('任务状态分布', '待确认/进行中/已完成比例', '📊'),
        ('月度出差趋势', '按月份统计出差数量变化', '📈'),
    ]
    
    for i, (title, desc, icon) in enumerate(stats_items):
        col = i % 2
        row = i // 2
        left = Inches(1.5 + col * 5.66)
        top = Inches(1.5 + row * 2.5)
        
        card = add_card(slide, left, top, Inches(5), Inches(2), f'{icon} {title}', desc, COLORS['secondary'])

def create_visualization_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '5. 可视化开发', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    chart_types = [
        ('柱状图', '展示部门员工数量、员工出差次数对比', '📊'),
        ('饼图', '展示任务状态分布、部门占比', '🥧'),
    ]
    
    for i, (chart, desc, icon) in enumerate(chart_types):
        left = Inches(2 + i * 4.66)
        card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, left, Inches(1.5), Inches(4.66), Inches(3), 
                         COLORS['bg_card'])
        card.text_frame.word_wrap = True
        
        p = card.text_frame.paragraphs[0]
        run_icon = p.add_run()
        run_icon.text = icon + '\n'
        set_font(run_icon, 36, True, COLORS['primary'])
        
        run_title = p.add_run()
        run_title.text = chart
        set_font(run_title, 24, True, COLORS['text_primary'])
        
        p = card.text_frame.add_paragraph()
        run_desc = p.add_run()
        run_desc.text = desc
        set_font(run_desc, 14, False, COLORS['text_secondary'])
    
    visual_features = [
        'CSS纯手绘实现，无需额外图表库',
        '响应式图表设计，适配不同屏幕',
        '悬停动画效果，交互体验良好',
        '数据实时更新，动态渲染',
    ]
    
    for i, feature in enumerate(visual_features):
        add_textbox(slide, Inches(2), Inches(5) + i * Inches(0.4), Inches(9.33), Inches(0.4), 
                    f'✨ {feature}', 14, False, COLORS['text_secondary'])

def create_integration_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '6. 系统集成', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    integration_items = [
        ('路由配置', '统一管理所有HTTP路由，员工端/管理员端分离', '🔗'),
        ('功能测试', '完成系统功能测试，确保各模块正常运行', '🧪'),
        ('启动脚本', '编写一键启动脚本，简化部署流程', '🚀'),
        ('项目文档', '撰写README文档，包含运行说明和使用指南', '📝'),
    ]
    
    for i, (title, desc, icon) in enumerate(integration_items):
        col = i % 2
        row = i // 2
        left = Inches(1.5 + col * 5.66)
        top = Inches(1.5 + row * 2.5)
        
        card = add_card(slide, left, top, Inches(5), Inches(2), f'{icon} {title}', desc, COLORS['success'])

def create_summary_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(0.5), Inches(11.33), Inches(0.5), 
                '7. 工作总结', 32, True, COLORS['primary'], PP_ALIGN.CENTER)
    
    achievements = [
        '✓ 完成出差申请审批模块开发',
        '✓ 完成出差任务管理模块开发',
        '✓ 实现高级查询功能（精确/模糊）',
        '✓ 开发统计分析模块',
        '✓ 实现柱状图、饼图可视化',
        '✓ 完成系统集成与项目文档',
    ]
    
    for i, item in enumerate(achievements):
        add_textbox(slide, Inches(2), Inches(1.5 + i * 0.5), Inches(9.33), Inches(0.5), 
                    item, 18, False, COLORS['success'])
    
    contributions = [
        ('功能模块', '管理员端高级功能（审批、任务、查询、统计）'),
        ('技术实现', '可视化图表开发、路由配置、系统测试'),
        ('文档编写', '项目README文档、使用说明'),
    ]
    
    for i, (label, value) in enumerate(contributions):
        card = add_shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, Inches(2 + i * 3.11), Inches(5), Inches(3), Inches(1.5), 
                         COLORS['bg_card'])
        card.text_frame.word_wrap = True
        
        p = card.text_frame.paragraphs[0]
        run_label = p.add_run()
        run_label.text = label + '\n'
        set_font(run_label, 14, True, COLORS['primary'])
        
        run_value = p.add_run()
        run_value.text = value
        set_font(run_value, 12, False, COLORS['text_secondary'])

def create_thanks_slide(prs, layouts):
    slide = prs.slides.add_slide(layouts['blank'])
    add_gradient_bg(slide)
    
    add_textbox(slide, Inches(1), Inches(3), Inches(11.33), Inches(1), 
                '谢谢观看！', 44, True, COLORS['primary'], PP_ALIGN.CENTER)
    add_textbox(slide, Inches(1), Inches(4.2), Inches(11.33), Inches(0.5), 
                '孔诚明 | 学号：2309060323', 20, False, COLORS['text_secondary'], PP_ALIGN.CENTER)

def main():
    prs = Presentation()
    prs.slide_width = Inches(13.33)
    prs.slide_height = Inches(7.5)
    
    blank_layout = prs.slide_layouts[6]
    layouts = {'blank': blank_layout}
    
    create_member_c_cover(prs, layouts)
    create_outline_slide(prs, layouts)
    create_approval_slide(prs, layouts)
    create_task_management_slide(prs, layouts)
    create_advanced_query_slide(prs, layouts)
    create_statistics_slide(prs, layouts)
    create_visualization_slide(prs, layouts)
    create_integration_slide(prs, layouts)
    create_summary_slide(prs, layouts)
    create_thanks_slide(prs, layouts)
    
    output_path = r"e:\微信download中心\信息系统综合设计课设\员工出差管理系统v2.0.1\成员C汇报PPT.pptx"
    prs.save(output_path)
    print(f"成员C汇报PPT已生成！保存到: {output_path}")

if __name__ == '__main__':
    main()
