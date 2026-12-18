// Optional browser smoke test: NODE_PATH must contain playwright.
const {chromium}=require('playwright');
const {pathToFileURL}=require('url');
const assert=require('node:assert/strict');
(async()=>{
 const browser=await chromium.launch({channel:process.env.BROWSER_CHANNEL||'msedge',headless:true});
 try {
  for (const mobile of [false,true]){
   const page=await browser.newPage({viewport:mobile?{width:390,height:844}:{width:1280,height:900},hasTouch:mobile});
   const errors=[];
   page.on('pageerror',e=>errors.push(e.message));
   await page.goto(pathToFileURL('dist/Abyss09.html').href);
   const start=page.locator('#start');
   if(mobile)await start.tap();else await page.keyboard.press('Space');
   await page.waitForFunction(()=>document.getElementById('start').innerText==='Пауза');
   for(let i=0;i<3;i++){
    if(mobile)await page.locator('[data-k="2"]').tap();else await page.keyboard.press('ArrowRight');
    await page.waitForTimeout(170);
   }
   await page.waitForFunction(()=>api.pearls()===1,null,{timeout:2500});
   await page.screenshot({path:mobile?'dist/mobile.png':'dist/browser.png'});
   await start.click();
   await page.waitForFunction(()=>document.getElementById('start').innerText==='Продолжить');
   await page.locator('#again').click();
   await page.waitForFunction(()=>api.pearls()===0);
   assert.deepEqual(errors,[]);
   console.log(mobile?'Touch OK':'Keyboard OK');
   await page.close();
  }
 }finally{await browser.close()}
})().catch(e=>{console.error(e);process.exitCode=1});
