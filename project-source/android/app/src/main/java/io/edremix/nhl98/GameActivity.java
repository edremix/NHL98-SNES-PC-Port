package io.edremix.nhl98;

import android.os.Bundle;
import android.view.*;
import android.widget.*;
import android.graphics.*;
import java.io.File;
import java.util.*;
import org.libsdl.app.SDLActivity;

public class GameActivity extends SDLActivity {
    final ArrayList<View> controls=new ArrayList<>();
    protected String[] getLibraries(){return new String[]{"SDL3","main"};}
    protected String[] getArguments(){File root=getExternalFilesDir(null);if(root==null)root=getFilesDir();return new String[]{"--no-launcher","--rom",new File(root,"NHL98-USA.sfc").getAbsolutePath()};}
    int dp(float x){return (int)(x*getResources().getDisplayMetrics().density+0.5f);}
    public void onCreate(Bundle state){super.onCreate(state);if(mLayout==null)return;
      // Dedicated controls keep multi-touch input separate from the game surface.
      Dpad pad=new Dpad(this);RelativeLayout.LayoutParams p=new RelativeLayout.LayoutParams(dp(156),dp(156));p.addRule(RelativeLayout.ALIGN_PARENT_LEFT);p.addRule(RelativeLayout.ALIGN_PARENT_BOTTOM);p.leftMargin=dp(16);p.bottomMargin=dp(16);mLayout.addView(pad,p);controls.add(pad);
      addKey("Y",KeyEvent.KEYCODE_A,RelativeLayout.ALIGN_PARENT_RIGHT,120,70);
      addKey("X",KeyEvent.KEYCODE_S,RelativeLayout.ALIGN_PARENT_RIGHT,68,122);
      addKey("B",KeyEvent.KEYCODE_Z,RelativeLayout.ALIGN_PARENT_RIGHT,68,18);
      addKey("A",KeyEvent.KEYCODE_X,RelativeLayout.ALIGN_PARENT_RIGHT,16,70);
      addKey("L",KeyEvent.KEYCODE_C,RelativeLayout.ALIGN_PARENT_LEFT,16,188);
      addKey("R",KeyEvent.KEYCODE_V,RelativeLayout.ALIGN_PARENT_RIGHT,16,188);
      Button start=key("START",KeyEvent.KEYCODE_ENTER);RelativeLayout.LayoutParams sp=new RelativeLayout.LayoutParams(dp(86),dp(48));sp.addRule(RelativeLayout.CENTER_HORIZONTAL);sp.addRule(RelativeLayout.ALIGN_PARENT_BOTTOM);sp.bottomMargin=dp(16);mLayout.addView(start,sp);controls.add(start);
      Button select=key("SELECT",KeyEvent.KEYCODE_SHIFT_RIGHT);RelativeLayout.LayoutParams sl=new RelativeLayout.LayoutParams(dp(90),dp(45));sl.addRule(RelativeLayout.CENTER_HORIZONTAL);sl.addRule(RelativeLayout.ALIGN_PARENT_BOTTOM);sl.bottomMargin=dp(68);mLayout.addView(select,sl);controls.add(select);
      Button toggle=new Button(this);toggle.setText("Controls");toggle.setAlpha(.65f);RelativeLayout.LayoutParams tp=new RelativeLayout.LayoutParams(dp(100),dp(45));tp.addRule(RelativeLayout.ALIGN_PARENT_RIGHT);tp.topMargin=dp(4);tp.rightMargin=dp(8);mLayout.addView(toggle,tp);toggle.setOnClickListener(v->{boolean show=controls.get(0).getVisibility()!=View.VISIBLE;for(View c:controls)c.setVisibility(show?View.VISIBLE:View.GONE);});
    }
    Button key(String label,int code){Button b=new Button(this);b.setText(label);b.setTextSize(12);b.setAlpha(.58f);b.setOnTouchListener((v,e)->{if(e.getActionMasked()==MotionEvent.ACTION_DOWN){onNativeKeyDown(code);return true;}if(e.getActionMasked()==MotionEvent.ACTION_UP||e.getActionMasked()==MotionEvent.ACTION_CANCEL){onNativeKeyUp(code);return true;}return true;});return b;}
    void addKey(String text,int code,int edge,int margin,int bottom){Button b=key(text,code);RelativeLayout.LayoutParams lp=new RelativeLayout.LayoutParams(dp(54),dp(54));lp.addRule(edge);lp.addRule(RelativeLayout.ALIGN_PARENT_BOTTOM);if(edge==RelativeLayout.ALIGN_PARENT_RIGHT)lp.rightMargin=dp(margin);else lp.leftMargin=dp(margin);lp.bottomMargin=dp(bottom);mLayout.addView(b,lp);controls.add(b);}
    static class Dpad extends View {
      Paint paint=new Paint(3);Set<Integer> held=new HashSet<>();
      Dpad(android.content.Context c){super(c);setAlpha(.58f);}
      protected void onDraw(Canvas canvas){paint.setColor(0xff243c50);canvas.drawRoundRect(0,0,getWidth(),getHeight(),22,22,paint);paint.setColor(Color.WHITE);paint.setTextAlign(Paint.Align.CENTER);paint.setTextSize(getWidth()/7f);canvas.drawText("UP",getWidth()/2f,getHeight()*.25f,paint);canvas.drawText("DOWN",getWidth()/2f,getHeight()*.87f,paint);canvas.drawText("<",getWidth()*.16f,getHeight()*.56f,paint);canvas.drawText(">",getWidth()*.84f,getHeight()*.56f,paint);}
      public boolean onTouchEvent(MotionEvent e){Set<Integer> next=new HashSet<>();int action=e.getActionMasked();if(action!=MotionEvent.ACTION_CANCEL&&action!=MotionEvent.ACTION_UP)for(int i=0;i<e.getPointerCount();i++){if(action==MotionEvent.ACTION_POINTER_UP&&i==e.getActionIndex())continue;float x=e.getX(i)/getWidth(),y=e.getY(i)/getHeight();if(x<.38f)next.add(KeyEvent.KEYCODE_DPAD_LEFT);if(x>.62f)next.add(KeyEvent.KEYCODE_DPAD_RIGHT);if(y<.38f)next.add(KeyEvent.KEYCODE_DPAD_UP);if(y>.62f)next.add(KeyEvent.KEYCODE_DPAD_DOWN);}for(int code:held)if(!next.contains(code))onNativeKeyUp(code);for(int code:next)if(!held.contains(code))onNativeKeyDown(code);held=next;return true;}
    }
}
