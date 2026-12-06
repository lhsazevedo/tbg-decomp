#include "02e51c_attr_query.h"

extern int empty[];
extern int polyIds2[];
extern int polyIds3[];
extern int polyIds4[];
extern int polyIds5[];
extern int polyIds36[];
extern int polyIds37[];
extern int polyIds38[];
extern int polyIds39[];
extern int polyIds40[];
extern int polyIds70[];
extern int polyIds71[];
extern int polyIds72[];
extern int polyIds73[];
extern int polyIds74[];
extern int polyIds75[];
extern int polyIds76[];
extern int polyIds77[];
extern int polyIds104[];
extern int polyIds105[];
extern int polyIds107[];
extern int polyIds108[];
extern int polyIds109[];
extern int polyIds110[];
extern int polyIds111[];
extern int polyIds112[];
extern int polyIds113[];
extern int polyIds116[];
extern int polyIds143[];
extern int polyIds144[];
extern int polyIds145[];
extern int polyIds146[];
extern int polyIds147[];
extern int polyIds148[];
extern int polyIds150[];
extern int polyIds152[];
extern int polyIds177[];
extern int polyIds178[];
extern int polyIds179[];
extern int polyIds180[];
extern int polyIds181[];
extern int polyIds182[];
extern int polyIds183[];
extern int polyIds184[];
extern int polyIds185[];
extern int polyIds186[];
extern int polyIds213[];
extern int polyIds216[];
extern int polyIds217[];
extern int polyIds219[];
extern int polyIds220[];
extern int polyIds253[];
extern int polyIds254[];
extern int polyIds286[];
extern int polyIds287[];
extern int polyIds288[];
extern int polyIds321[];
extern int polyIds322[];
extern int polyIds354[];
extern int polyIds355[];
extern int polyIds356[];
extern int polyIds388[];
extern int polyIds389[];
extern int polyIds390[];
extern int polyIds423[];
extern int polyIds424[];
extern int polyIds458[];
extern int polyIds459[];
extern int polyIds492[];
extern int polyIds493[];
extern int polyIds494[];
extern int polyIds495[];
extern int polyIds496[];
extern int polyIds497[];
extern int polyIds498[];
extern int polyIds499[];
extern int polyIds527[];
extern int polyIds528[];
extern int polyIds529[];
extern int polyIds530[];
extern int polyIds531[];
extern int polyIds532[];
extern int polyIds533[];
extern int polyIds561[];
extern int polyIds562[];
extern int polyIds563[];
extern int polyIds564[];
extern int polyIds565[];
extern int polyIds566[];
extern int polyIds567[];
extern int polyIds596[];
extern int polyIds597[];
extern int polyIds598[];
extern int polyIds631[];
extern int polyIds632[];
extern int polyIds665[];
extern int polyIds666[];
extern int polyIds699[];
extern int polyIds700[];
extern int polyIds701[];
extern int polyIds734[];
extern int polyIds735[];
extern int polyIds736[];
extern int polyIds737[];
extern int polyIds738[];
extern int polyIds739[];
extern int polyIds740[];
extern int polyIds768[];
extern int polyIds769[];
extern int polyIds770[];
extern int polyIds771[];
extern int polyIds772[];
extern int polyIds773[];
extern int polyIds774[];
extern int polyIds775[];
extern int polyIds802[];
extern int polyIds803[];
extern int polyIds804[];
extern int polyIds805[];
extern int polyIds806[];
extern int polyIds807[];
extern int polyIds808[];
extern int polyIds809[];
extern int polyIds836[];
extern int polyIds837[];
extern int polyIds838[];
extern int polyIds839[];
extern int polyIds840[];
extern int polyIds841[];
extern int polyIds842[];
extern int polyIds843[];
extern int polyIds844[];
extern int polyIds870[];
extern int polyIds871[];
extern int polyIds872[];
extern int polyIds873[];
extern int polyIds874[];
extern int polyIds875[];
extern int polyIds876[];
extern int polyIds877[];
extern int polyIds878[];
extern int polyIds908[];
extern int polyIds909[];
extern int polyIds910[];
extern int polyIds943[];
extern int polyIds944[];
extern int polyIds945[];
extern int polyIds977[];
extern int polyIds978[];
extern int polyIds1011[];
extern int polyIds1012[];
extern int polyIds1013[];
extern int polyIds1014[];
extern int polyIds1015[];
extern int polyIds1016[];
extern int polyIds1017[];
extern int polyIds1045[];
extern int polyIds1046[];
extern int polyIds1047[];
extern int polyIds1048[];
extern int polyIds1049[];
extern int polyIds1050[];
extern int polyIds1051[];
extern int polyIds1081[];
extern int polyIds1082[];
extern AttrCell cells[];
extern AttrVertex verts[];
extern int vertexIds0[];
extern int vertexIds1[];
extern int vertexIds2[];
extern int vertexIds3[];
extern int vertexIds4[];
extern int vertexIds5[];
extern int vertexIds6[];
extern int vertexIds7[];
extern int vertexIds8[];
extern int vertexIds9[];
extern int vertexIds10[];
extern int vertexIds11[];
extern int vertexIds12[];
extern int vertexIds13[];
extern int vertexIds14[];
extern int vertexIds15[];
extern int vertexIds16[];
extern int vertexIds17[];
extern int vertexIds18[];
extern int vertexIds19[];
extern int vertexIds20[];
extern int vertexIds21[];
extern int vertexIds22[];
extern int vertexIds23[];
extern int vertexIds24[];
extern int vertexIds25[];
extern int vertexIds26[];
extern int vertexIds27[];
extern int vertexIds28[];
extern int vertexIds29[];
extern int vertexIds30[];
extern int vertexIds31[];
extern int vertexIds32[];
extern int vertexIds33[];
extern int vertexIds34[];
extern int vertexIds35[];
extern int vertexIds36[];
extern int vertexIds37[];
extern int vertexIds38[];
extern int vertexIds39[];
extern int vertexIds40[];
extern int vertexIds41[];
extern int vertexIds42[];
extern int vertexIds43[];
extern int vertexIds44[];
extern int vertexIds45[];
extern int vertexIds46[];
extern int vertexIds47[];
extern int vertexIds48[];
extern int vertexIds49[];
extern int vertexIds50[];
extern int vertexIds51[];
extern int vertexIds52[];
extern int vertexIds53[];
extern int vertexIds54[];
extern int vertexIds55[];
extern int vertexIds56[];
extern int vertexIds57[];
extern int vertexIds58[];
extern int vertexIds59[];
extern int vertexIds60[];
extern int vertexIds61[];
extern int vertexIds62[];
extern int vertexIds63[];
extern int vertexIds64[];
extern int vertexIds65[];
extern int vertexIds66[];
extern int vertexIds67[];
extern int vertexIds68[];
extern int vertexIds69[];
extern int vertexIds70[];
extern int vertexIds71[];
extern int vertexIds72[];
extern int vertexIds73[];
extern int vertexIds74[];
extern int vertexIds75[];
extern int vertexIds76[];
extern int vertexIds77[];
extern int vertexIds78[];
extern int vertexIds79[];
extern int vertexIds80[];
extern int vertexIds81[];
extern int vertexIds82[];
extern int vertexIds83[];
extern int vertexIds84[];
extern int vertexIds85[];
extern int vertexIds86[];
extern int vertexIds87[];
extern int vertexIds88[];
extern int vertexIds89[];
extern int vertexIds90[];
extern int vertexIds91[];
extern int vertexIds92[];
extern int vertexIds93[];
extern int vertexIds94[];
extern int vertexIds95[];
extern int vertexIds96[];
extern int vertexIds97[];
extern int vertexIds98[];
extern int vertexIds99[];
extern int vertexIds100[];
extern int vertexIds101[];
extern int vertexIds102[];
extern int vertexIds103[];
extern int vertexIds104[];
extern int vertexIds105[];
extern int vertexIds106[];
extern int vertexIds107[];
extern int vertexIds108[];
extern int vertexIds109[];
extern int vertexIds110[];
extern int vertexIds111[];
extern int vertexIds112[];
extern int vertexIds113[];
extern int vertexIds114[];
extern int vertexIds115[];
extern int vertexIds116[];
extern int vertexIds117[];
extern int vertexIds118[];
extern int vertexIds119[];
extern int vertexIds120[];
extern int vertexIds121[];
extern int vertexIds122[];
extern int vertexIds123[];
extern int vertexIds124[];
extern int vertexIds125[];
extern int vertexIds126[];
extern int vertexIds127[];
extern int vertexIds128[];
extern int vertexIds129[];
extern int vertexIds130[];
extern int vertexIds131[];
extern int vertexIds132[];
extern int vertexIds133[];
extern int vertexIds134[];
extern int vertexIds135[];
extern int vertexIds136[];
extern int vertexIds137[];
extern int vertexIds138[];
extern int vertexIds139[];
extern int vertexIds140[];
extern int vertexIds141[];
extern int vertexIds142[];
extern int vertexIds143[];
extern int vertexIds144[];
extern int vertexIds145[];
extern int vertexIds146[];
extern int vertexIds147[];
extern int vertexIds148[];
extern int vertexIds149[];
extern int vertexIds150[];
extern int vertexIds151[];
extern int vertexIds152[];
extern int vertexIds153[];
extern int vertexIds154[];
extern int vertexIds155[];
extern int vertexIds156[];
extern int vertexIds157[];
extern int vertexIds158[];
extern int vertexIds159[];
extern int vertexIds160[];
extern int vertexIds161[];
extern int vertexIds162[];
extern int vertexIds163[];
extern int vertexIds164[];
extern int vertexIds165[];
extern int vertexIds166[];
extern int vertexIds167[];
extern int vertexIds168[];
extern int vertexIds169[];
extern int vertexIds170[];
extern int vertexIds171[];
extern int vertexIds172[];
extern int vertexIds173[];
extern int vertexIds174[];
extern int vertexIds175[];
extern int vertexIds176[];
extern int vertexIds177[];
extern int vertexIds178[];
extern int vertexIds179[];
extern int vertexIds180[];
extern int vertexIds181[];
extern int vertexIds182[];
extern int vertexIds183[];
extern int vertexIds184[];
extern int vertexIds185[];
extern int vertexIds186[];
extern int vertexIds187[];
extern int vertexIds188[];
extern int vertexIds189[];
extern int vertexIds190[];
extern int vertexIds191[];
extern int vertexIds192[];
extern int vertexIds193[];
extern int vertexIds194[];
extern int vertexIds195[];
extern int vertexIds196[];
extern int vertexIds197[];
extern int vertexIds198[];
extern int vertexIds199[];
extern int vertexIds200[];
extern int vertexIds201[];
extern int vertexIds202[];
extern int vertexIds203[];
extern int vertexIds204[];
extern int vertexIds205[];
extern int vertexIds206[];
extern int vertexIds207[];
extern int vertexIds208[];
extern int vertexIds209[];
extern int vertexIds210[];
extern int vertexIds211[];
extern int vertexIds212[];
extern int vertexIds213[];
extern int vertexIds214[];
extern int vertexIds215[];
extern int vertexIds216[];
extern int vertexIds217[];
extern int vertexIds218[];
extern int vertexIds219[];
extern int vertexIds220[];
extern int vertexIds221[];
extern int vertexIds222[];
extern int vertexIds223[];
extern int vertexIds224[];
extern int vertexIds225[];
extern int vertexIds226[];
extern int vertexIds227[];
extern int vertexIds228[];
extern int vertexIds229[];
extern int vertexIds230[];
extern int vertexIds231[];
extern int vertexIds232[];
extern int vertexIds233[];
extern int vertexIds234[];
extern int vertexIds235[];
extern int vertexIds236[];
extern int vertexIds237[];
extern int vertexIds238[];
extern int vertexIds239[];
extern int vertexIds240[];
extern int vertexIds241[];
extern int vertexIds242[];
extern int vertexIds243[];
extern int vertexIds244[];
extern int vertexIds245[];
extern int vertexIds246[];
extern int vertexIds247[];
extern int vertexIds248[];
extern int vertexIds249[];
extern int vertexIds250[];
extern int vertexIds251[];
extern int vertexIds252[];
extern int vertexIds253[];
extern int vertexIds254[];
extern int vertexIds255[];
extern int vertexIds256[];
extern int vertexIds257[];
extern int vertexIds258[];
extern int vertexIds259[];
extern int vertexIds260[];
extern int vertexIds261[];
extern int vertexIds262[];
extern int vertexIds263[];
extern int vertexIds264[];
extern int vertexIds265[];
extern int vertexIds266[];
extern int vertexIds267[];
extern int vertexIds268[];
extern int vertexIds269[];
extern int vertexIds270[];
extern int vertexIds271[];
extern int vertexIds272[];
extern int vertexIds273[];
extern int vertexIds274[];
extern int vertexIds275[];
extern int vertexIds276[];
extern int vertexIds277[];
extern int vertexIds278[];
extern int vertexIds279[];
extern int vertexIds280[];
extern int vertexIds281[];
extern int vertexIds282[];
extern int vertexIds283[];
extern int vertexIds284[];
extern int vertexIds285[];
extern int vertexIds286[];
extern int vertexIds287[];
extern int vertexIds288[];
extern int vertexIds289[];
extern int vertexIds290[];
extern int vertexIds291[];
extern int vertexIds292[];
extern int vertexIds293[];
extern int vertexIds294[];
extern int vertexIds295[];
extern int vertexIds296[];
extern int vertexIds297[];
extern int vertexIds298[];
extern int vertexIds299[];
extern int vertexIds300[];
extern int vertexIds301[];
extern int vertexIds302[];
extern int vertexIds303[];
extern int vertexIds304[];
extern int vertexIds305[];
extern int vertexIds306[];
extern int vertexIds307[];
extern int vertexIds308[];
extern int vertexIds309[];
extern int vertexIds310[];
extern int vertexIds311[];
extern int vertexIds312[];
extern int vertexIds313[];
extern int vertexIds314[];
extern int vertexIds315[];
extern int vertexIds316[];
extern int vertexIds317[];
extern int vertexIds318[];
extern int vertexIds319[];
extern int vertexIds320[];
extern int vertexIds321[];
extern int vertexIds322[];
extern int vertexIds323[];
extern int vertexIds324[];
extern int vertexIds325[];
extern int vertexIds326[];
extern int vertexIds327[];
extern int vertexIds328[];
extern int vertexIds329[];
extern int vertexIds330[];
extern int vertexIds331[];
extern int vertexIds332[];
extern int vertexIds333[];
extern int vertexIds334[];
extern int vertexIds335[];
extern int vertexIds336[];
extern int vertexIds337[];
extern int vertexIds338[];
extern int vertexIds339[];
extern int vertexIds340[];
extern int vertexIds341[];
extern int vertexIds342[];
extern int vertexIds343[];
extern int vertexIds344[];
extern int vertexIds345[];
extern int vertexIds346[];
extern int vertexIds347[];
extern int vertexIds348[];
extern int vertexIds349[];
extern int vertexIds350[];
extern int vertexIds351[];
extern int vertexIds352[];
extern int vertexIds353[];
extern int vertexIds354[];
extern int vertexIds355[];
extern int vertexIds356[];
extern int vertexIds357[];
extern int vertexIds358[];
extern int vertexIds359[];
extern int vertexIds360[];
extern int vertexIds361[];
extern int vertexIds362[];
extern int vertexIds363[];
extern int vertexIds364[];
extern int vertexIds365[];
extern int vertexIds366[];
extern int vertexIds367[];
extern int vertexIds368[];
extern int vertexIds369[];
extern int vertexIds370[];
extern int vertexIds371[];
extern int vertexIds372[];
extern int vertexIds373[];
extern int vertexIds374[];
extern int vertexIds375[];
extern int vertexIds376[];
extern int vertexIds377[];
extern int vertexIds378[];
extern int vertexIds379[];
extern int vertexIds380[];
extern int vertexIds381[];
extern int vertexIds382[];
extern int vertexIds383[];
extern int vertexIds384[];
extern int vertexIds385[];
extern int vertexIds386[];
extern int vertexIds387[];
extern int vertexIds388[];
extern int vertexIds389[];
extern int vertexIds390[];
extern int vertexIds391[];
extern int vertexIds392[];
extern int vertexIds393[];
extern int vertexIds394[];
extern int vertexIds395[];
extern int vertexIds396[];
extern int vertexIds397[];
extern int vertexIds398[];
extern int vertexIds399[];
extern int vertexIds400[];
extern int vertexIds401[];
extern int vertexIds402[];
extern int vertexIds403[];
extern int vertexIds404[];
extern int vertexIds405[];
extern int vertexIds406[];
extern int vertexIds407[];
extern int vertexIds408[];
extern int vertexIds409[];
extern int vertexIds410[];
extern int vertexIds411[];
extern int vertexIds412[];
extern int vertexIds413[];
extern int vertexIds414[];
extern int vertexIds415[];
extern int vertexIds416[];
extern int vertexIds417[];
extern int vertexIds418[];
extern int vertexIds419[];
extern int vertexIds420[];
extern int vertexIds421[];
extern int vertexIds422[];
extern int vertexIds423[];
extern int vertexIds424[];
extern int vertexIds425[];
extern int vertexIds426[];
extern int vertexIds427[];
extern int vertexIds428[];
extern int vertexIds429[];
extern int vertexIds430[];
extern int vertexIds431[];
extern int vertexIds432[];
extern int vertexIds433[];
extern int vertexIds434[];
extern int vertexIds435[];
extern int vertexIds436[];
extern int vertexIds437[];
extern int vertexIds438[];
extern int vertexIds439[];
extern int vertexIds440[];
extern int vertexIds441[];
extern int vertexIds442[];
extern int vertexIds443[];
extern int vertexIds444[];
extern int vertexIds445[];
extern int vertexIds446[];
extern int vertexIds447[];
extern int vertexIds448[];
extern int vertexIds449[];
extern int vertexIds450[];
extern int vertexIds451[];
extern int vertexIds452[];
extern int vertexIds453[];
extern int vertexIds454[];
extern int vertexIds455[];
extern int vertexIds456[];
extern int vertexIds457[];
extern int vertexIds458[];
extern int vertexIds459[];
extern int vertexIds460[];
extern int vertexIds461[];
extern int vertexIds462[];
extern int vertexIds463[];
extern int vertexIds464[];
extern int vertexIds465[];
extern int vertexIds466[];
extern int vertexIds467[];
extern int vertexIds468[];
extern int vertexIds469[];
extern int vertexIds470[];
extern int vertexIds471[];
extern int vertexIds472[];
extern int vertexIds473[];
extern int vertexIds474[];
extern int vertexIds475[];
extern int vertexIds476[];
extern int vertexIds477[];
extern int vertexIds478[];
extern int vertexIds479[];
extern int vertexIds480[];
extern int vertexIds481[];
extern int vertexIds482[];
extern int vertexIds483[];
extern int vertexIds484[];
extern int vertexIds485[];
extern int vertexIds486[];
extern int vertexIds487[];
extern int vertexIds488[];
extern int vertexIds489[];
extern int vertexIds490[];
extern int vertexIds491[];
extern int vertexIds492[];
extern int vertexIds493[];
extern int vertexIds494[];
extern int vertexIds495[];
extern int vertexIds496[];
extern int vertexIds497[];
extern int vertexIds498[];
extern int vertexIds499[];
extern int vertexIds500[];
extern int vertexIds501[];
extern int vertexIds502[];
extern int vertexIds503[];
extern int vertexIds504[];
extern int vertexIds505[];
extern int vertexIds506[];
extern int vertexIds507[];
extern int vertexIds508[];
extern int vertexIds509[];
extern int vertexIds510[];
extern int vertexIds511[];
extern int vertexIds512[];
extern int vertexIds513[];
extern int vertexIds514[];
extern int vertexIds515[];
extern int vertexIds516[];
extern int vertexIds517[];
extern int vertexIds518[];
extern int vertexIds519[];
extern int vertexIds520[];
extern int vertexIds521[];
extern int vertexIds522[];
extern int vertexIds523[];
extern int vertexIds524[];
extern int vertexIds525[];
extern int vertexIds526[];
extern int vertexIds527[];
extern int vertexIds528[];
extern int vertexIds529[];
extern int vertexIds530[];
extern int vertexIds531[];
extern int vertexIds532[];
extern int vertexIds533[];
extern int vertexIds534[];
extern int vertexIds535[];
extern int vertexIds536[];
extern int vertexIds537[];
extern int vertexIds538[];
extern int vertexIds539[];
extern int vertexIds540[];
extern int vertexIds541[];
extern int vertexIds542[];
extern int vertexIds543[];
extern int vertexIds544[];
extern int vertexIds545[];
extern int vertexIds546[];
extern int vertexIds547[];
extern int vertexIds548[];
extern int vertexIds549[];
extern int vertexIds550[];
extern int vertexIds551[];
extern int vertexIds552[];
extern int vertexIds553[];
extern int vertexIds554[];
extern int vertexIds555[];
extern int vertexIds556[];
extern int vertexIds557[];
extern int vertexIds558[];
extern int vertexIds559[];
extern int vertexIds560[];
extern int vertexIds561[];
extern int vertexIds562[];
extern int vertexIds563[];
extern int vertexIds564[];
extern int vertexIds565[];
extern int vertexIds566[];
extern int vertexIds567[];
extern int vertexIds568[];
extern int vertexIds569[];
extern int vertexIds570[];
extern int vertexIds571[];
extern int vertexIds572[];
extern int vertexIds573[];
extern int vertexIds574[];
extern int vertexIds575[];
extern int vertexIds576[];
extern int vertexIds577[];
extern int vertexIds578[];
extern int vertexIds579[];
extern int vertexIds580[];
extern int vertexIds581[];
extern int vertexIds582[];
extern int vertexIds583[];
extern int vertexIds584[];
extern int vertexIds585[];
extern int vertexIds586[];
extern int vertexIds587[];
extern int vertexIds588[];
extern int vertexIds589[];
extern int vertexIds590[];
extern int vertexIds591[];
extern int vertexIds592[];
extern int vertexIds593[];
extern int vertexIds594[];
extern int vertexIds595[];
extern int vertexIds596[];
extern int vertexIds597[];
extern int vertexIds598[];
extern int vertexIds599[];
extern int vertexIds600[];
extern int vertexIds601[];
extern int vertexIds602[];
extern int vertexIds603[];
extern int vertexIds604[];
extern int vertexIds605[];
extern int vertexIds606[];
extern int vertexIds607[];
extern int vertexIds608[];
extern int vertexIds609[];
extern int vertexIds610[];
extern int vertexIds611[];
extern int vertexIds612[];
extern int vertexIds613[];
extern int vertexIds614[];
extern int vertexIds615[];
extern int vertexIds616[];
extern int vertexIds617[];
extern int vertexIds618[];
extern int vertexIds619[];
extern int vertexIds620[];
extern int vertexIds621[];
extern int vertexIds622[];
extern int vertexIds623[];
extern int vertexIds624[];
extern int vertexIds625[];
extern int vertexIds626[];
extern int vertexIds627[];
extern int vertexIds628[];
extern int vertexIds629[];
extern int vertexIds630[];
extern int vertexIds631[];
extern int vertexIds632[];
extern int vertexIds633[];
extern int vertexIds634[];
extern int vertexIds635[];
extern int vertexIds636[];
extern int vertexIds637[];
extern int vertexIds638[];
extern int vertexIds639[];
extern int vertexIds640[];
extern int vertexIds641[];
extern int vertexIds642[];
extern int vertexIds643[];
extern int vertexIds644[];
extern int vertexIds645[];
extern int vertexIds646[];
extern int vertexIds647[];
extern int vertexIds648[];
extern int vertexIds649[];
extern int vertexIds650[];
extern int vertexIds651[];
extern int vertexIds652[];
extern int vertexIds653[];
extern int vertexIds654[];
extern int vertexIds655[];
extern int vertexIds656[];
extern int vertexIds657[];
extern int vertexIds658[];
extern int vertexIds659[];
extern int vertexIds660[];
extern int vertexIds661[];
extern int vertexIds662[];
extern int vertexIds663[];
extern int vertexIds664[];
extern int vertexIds665[];
extern int vertexIds666[];
extern int vertexIds667[];
extern int vertexIds668[];
extern int vertexIds669[];
extern int vertexIds670[];
extern int vertexIds671[];
extern int vertexIds672[];
extern int vertexIds673[];
extern int vertexIds674[];
extern int vertexIds675[];
extern int vertexIds676[];
extern int vertexIds677[];
extern int vertexIds678[];
extern int vertexIds679[];
extern int vertexIds680[];
extern int vertexIds681[];
extern int vertexIds682[];
extern int vertexIds683[];
extern int vertexIds684[];
extern int vertexIds685[];
extern int vertexIds686[];
extern int vertexIds687[];
extern int vertexIds688[];
extern int vertexIds689[];
extern int vertexIds690[];
extern int vertexIds691[];
extern int vertexIds692[];
extern int vertexIds693[];
extern int vertexIds694[];
extern int vertexIds695[];
extern int vertexIds696[];
extern int vertexIds697[];
extern int vertexIds698[];
extern int vertexIds699[];
extern int vertexIds700[];
extern int vertexIds701[];
extern int vertexIds702[];
extern int vertexIds703[];
extern int vertexIds704[];
extern int vertexIds705[];
extern int vertexIds706[];
extern int vertexIds707[];
extern int vertexIds708[];
extern int vertexIds709[];
extern int vertexIds710[];
extern int vertexIds711[];
extern int vertexIds712[];
extern int vertexIds713[];
extern int vertexIds714[];
extern int vertexIds715[];
extern int vertexIds716[];
extern int vertexIds717[];
extern int vertexIds718[];
extern int vertexIds719[];
extern int vertexIds720[];
extern int vertexIds721[];
extern int vertexIds722[];
extern int vertexIds723[];
extern int vertexIds724[];
extern int vertexIds725[];
extern int vertexIds726[];
extern int vertexIds727[];
extern int vertexIds728[];
extern int vertexIds729[];
extern int vertexIds730[];
extern int vertexIds731[];
extern int vertexIds732[];
extern int vertexIds733[];
extern int vertexIds734[];
extern int vertexIds735[];
extern int vertexIds736[];
extern int vertexIds737[];
extern int vertexIds738[];
extern int vertexIds739[];
extern int vertexIds740[];
extern int vertexIds741[];
extern int vertexIds742[];
extern int vertexIds743[];
extern int vertexIds744[];
extern int vertexIds745[];
extern int vertexIds746[];
extern int vertexIds747[];
extern int vertexIds748[];
extern int vertexIds749[];
extern int vertexIds750[];
extern int vertexIds751[];
extern int vertexIds752[];
extern int vertexIds753[];
extern int vertexIds754[];
extern int vertexIds755[];
extern int vertexIds756[];
extern int vertexIds757[];
extern int vertexIds758[];
extern int vertexIds759[];
extern int vertexIds760[];
extern int vertexIds761[];
extern int vertexIds762[];
extern int vertexIds763[];
extern int vertexIds764[];
extern int vertexIds765[];
extern int vertexIds766[];
extern int vertexIds767[];
extern int vertexIds768[];
extern int vertexIds769[];
extern int vertexIds770[];
extern int vertexIds771[];
extern int vertexIds772[];
extern int vertexIds773[];
extern int vertexIds774[];
extern int vertexIds775[];
extern int vertexIds776[];
extern int vertexIds777[];
extern int vertexIds778[];
extern int vertexIds779[];
extern int vertexIds780[];
extern int vertexIds781[];
extern int vertexIds782[];
extern int vertexIds783[];
extern int vertexIds784[];
extern int vertexIds785[];
extern int vertexIds786[];
extern int vertexIds787[];
extern int vertexIds788[];
extern int vertexIds789[];
extern int vertexIds790[];
extern int vertexIds791[];
extern int vertexIds792[];
extern int vertexIds793[];
extern int vertexIds794[];
extern int vertexIds795[];
extern int vertexIds796[];
extern int vertexIds797[];
extern int vertexIds798[];
extern int vertexIds799[];
extern int vertexIds800[];
extern int vertexIds801[];
extern int vertexIds802[];
extern int vertexIds803[];
extern int vertexIds804[];
extern int vertexIds805[];
extern int vertexIds806[];
extern int vertexIds807[];
extern int vertexIds808[];
extern int vertexIds809[];
extern int vertexIds810[];
extern int vertexIds811[];
extern int vertexIds812[];
extern int vertexIds813[];
extern int vertexIds814[];
extern int vertexIds815[];
extern int vertexIds816[];
extern int vertexIds817[];
extern int vertexIds818[];
extern int vertexIds819[];
extern int vertexIds820[];
extern int vertexIds821[];
extern int vertexIds822[];
extern int vertexIds823[];
extern int vertexIds824[];
extern int vertexIds825[];
extern int vertexIds826[];
extern int vertexIds827[];
extern int vertexIds828[];
extern int vertexIds829[];
extern int vertexIds830[];
extern int vertexIds831[];
extern int vertexIds832[];
extern int vertexIds833[];
extern int vertexIds834[];
extern int vertexIds835[];
extern int vertexIds836[];
extern int vertexIds837[];
extern int vertexIds838[];
extern int vertexIds839[];
extern int vertexIds840[];
extern int vertexIds841[];
extern int vertexIds842[];
extern int vertexIds843[];
extern int vertexIds844[];
extern int vertexIds845[];
extern int vertexIds846[];
extern int vertexIds847[];
extern int vertexIds848[];
extern int vertexIds849[];
extern int vertexIds850[];
extern int vertexIds851[];
extern int vertexIds852[];
extern int vertexIds853[];
extern int vertexIds854[];
extern int vertexIds855[];
extern int vertexIds856[];
extern int vertexIds857[];
extern int vertexIds858[];
extern int vertexIds859[];
extern int vertexIds860[];
extern int vertexIds861[];
extern int vertexIds862[];
extern int vertexIds863[];
extern int vertexIds864[];
extern int vertexIds865[];
extern int vertexIds866[];
extern int vertexIds867[];
extern int vertexIds868[];
extern int vertexIds869[];
extern int vertexIds870[];
extern int vertexIds871[];
extern int vertexIds872[];
extern int vertexIds873[];
extern int vertexIds874[];
extern int vertexIds875[];
extern int vertexIds876[];
extern int vertexIds877[];
extern int vertexIds878[];
extern int vertexIds879[];
extern int vertexIds880[];
extern int vertexIds881[];
extern int vertexIds882[];
extern int vertexIds883[];
extern int vertexIds884[];
extern int vertexIds885[];
extern int vertexIds886[];
extern int vertexIds887[];
extern int vertexIds888[];
extern int vertexIds889[];
extern int vertexIds890[];
extern int vertexIds891[];
extern int vertexIds892[];
extern int vertexIds893[];
extern int vertexIds894[];
extern int vertexIds895[];
extern int vertexIds896[];
extern int vertexIds897[];
extern int vertexIds898[];
extern int vertexIds899[];
extern int vertexIds900[];
extern int vertexIds901[];
extern int vertexIds902[];
extern int vertexIds903[];
extern int vertexIds904[];
extern int vertexIds905[];
extern int vertexIds906[];
extern int vertexIds907[];
extern int vertexIds908[];
extern int vertexIds909[];
extern int vertexIds910[];
extern int vertexIds911[];
extern int vertexIds912[];
extern int vertexIds913[];
extern int vertexIds914[];
extern int vertexIds915[];
extern int vertexIds916[];
extern int vertexIds917[];
extern int vertexIds918[];
extern int vertexIds919[];
extern int vertexIds920[];
extern int vertexIds921[];
extern int vertexIds922[];
extern int vertexIds923[];
extern int vertexIds924[];
extern int vertexIds925[];
extern int vertexIds926[];
extern int vertexIds927[];
extern int vertexIds928[];
extern int vertexIds929[];
extern int vertexIds930[];
extern int vertexIds931[];
extern int vertexIds932[];
extern int vertexIds933[];
extern AttrPoly polys[];

AttrGrid grid = {
    /* cellsX_0x00, cellsZ_0x04       */ 34, 34,
    /* cellSizeX_0x08, cellSizeZ_0x0c */ 150.0f, 150.0f,
    /* cells_0x10                     */ cells,
    /* polys_0x14                     */ polys,
    /* verts_0x18                     */ verts,
};

int empty[] = { 0 };

int polyIds2[] = { 97 };
int polyIds3[] = { 95, 96, 97, 519, 520, 527, 528, 531, 532, 533, 536, 538 };
int polyIds4[] = { 256, 514, 517, 518, 520, 527, 531, 907 };
int polyIds5[] = { 907 };
int polyIds36[] = { 5, 6, 97, 908 };
int polyIds37[] = {
    5, 13, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 255, 373,
    374, 519, 520, 521, 522, 523, 524, 525, 526, 529, 530, 532, 534, 535, 537,
    887, 888, 889, 890, 891, 892, 908, 915,
};
int polyIds38[] = {
    0, 1, 99, 100, 101, 102, 103, 104, 256, 257, 375, 376, 512, 513, 514, 515,
    516, 517, 520, 522, 524, 525, 530, 589, 590, 591, 592, 593, 609, 610, 611,
    616, 617, 849, 865, 866, 867, 868, 869, 870, 871, 872, 873, 874, 875, 876,
    877, 878, 879, 880, 881, 882, 883, 884, 885, 886, 899, 900, 901, 902, 903,
    904, 905, 906, 907, 914,
};
int polyIds39[] = { 376, 618, 907, 910 };
int polyIds40[] = { 910, 913 };
int polyIds70[] = { 5, 6, 8, 9, 10, 253, 254 };
int polyIds71[] = { 5, 7, 8, 9, 11, 12, 13, 253, 254, 888, 891 };
int polyIds72[] = { 104, 376, 379, 380, 381, 617, 849, 864, 865, 899, 914 };
int polyIds73[] = {
    105, 106, 107, 108, 109, 110, 258, 259, 260, 261, 376, 377, 378, 379, 380,
    381, 382, 383, 385, 386, 545, 546, 547, 618, 864, 898, 910, 911, 912,
};
int polyIds74[] = {
    111, 112, 113, 114, 115, 116, 118, 262, 263, 264, 265, 266, 384, 385, 386,
    387, 547, 619, 862, 863, 910, 912, 913,
};
int polyIds75[] = { 116, 619, 909 };
int polyIds76[] = { 832, 909 };
int polyIds77[] = { 832, 847 };
int polyIds104[] = { 253 };
int polyIds105[] = { 253 };
int polyIds107[] = { 911, 912 };
int polyIds108[] = {
    116, 117, 118, 619, 620, 621, 622, 623, 624, 625, 861, 862, 863, 897, 912,
};
int polyIds109[] = {
    2, 3, 4, 14, 15, 16, 17, 116, 117, 619, 620, 622, 786, 850, 851, 855, 856,
    857, 858, 859, 860, 861, 893, 894, 896, 909,
};
int polyIds110[] = {
    15, 16, 17, 267, 270, 271, 272, 388, 548, 549, 550, 733, 734, 735, 826, 827,
    828, 829, 830, 832, 833, 852, 853, 854, 855, 856, 894, 895, 909,
};
int polyIds111[] = { 832, 847 };
int polyIds112[] = { 845 };
int polyIds113[] = { 845 };
int polyIds116[] = { 848 };
int polyIds143[] = { 831, 894 };
int polyIds144[] = {
    268, 269, 270, 271, 272, 388, 389, 548, 549, 551, 552, 553, 594, 595, 596,
    597, 598, 599, 827, 831, 894,
};
int polyIds145[] = {
    273, 274, 554, 555, 556, 557, 559, 562, 594, 596, 598, 821, 822, 823, 824,
    825, 834, 835, 836, 846, 847,
};
int polyIds146[] = {
    273, 274, 275, 276, 278, 279, 391, 557, 558, 559, 560, 561, 562, 563, 564,
    565, 600, 601, 602, 845,
};
int polyIds147[] = {
    275, 276, 277, 278, 279, 390, 391, 392, 393, 394, 395, 396, 397, 566, 568,
    845,
};
int polyIds148[] = { 566, 568, 837 };
int polyIds150[] = { 848 };
int polyIds152[] = { 819 };
int polyIds177[] = { 831 };
int polyIds178[] = { 831 };
int polyIds179[] = { 846 };
int polyIds180[] = { 275, 276, 844 };
int polyIds181[] = { 275, 276, 390, 393, 394, 395, 566, 567, 568, 844 };
int polyIds182[] = {
    280, 281, 282, 283, 284, 293, 297, 398, 399, 400, 566, 567, 568, 569, 570,
    571, 603, 604, 605, 626, 627, 801, 837, 838,
};
int polyIds183[] = {
    119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133,
    134, 290, 291, 292, 293, 294, 295, 296, 297, 401, 539, 540, 541, 571, 801,
    802, 803, 820,
};
int polyIds184[] = {
    130, 133, 134, 135, 136, 137, 138, 139, 140, 141, 298, 299, 300, 341, 342,
    343, 344, 345, 346, 347, 539, 820, 848,
};
int polyIds185[] = { 25, 135, 137, 139, 141, 142, 143, 144, 145, 614, 842 };
int polyIds186[] = {
    18, 19, 20, 21, 22, 23, 24, 25, 145, 285, 286, 287, 288, 289, 368, 369, 370,
    402, 606, 612, 613, 614, 804, 805, 806, 816, 817, 818, 819, 841, 842, 843,
};
int polyIds213[] = { 846 };
int polyIds216[] = { 838 };
int polyIds217[] = { 803 };
int polyIds219[] = { 25, 809, 810, 811, 813 };
int polyIds220[] = { 22, 24, 25, 402, 809, 810, 811, 813, 814, 815 };
int polyIds253[] = { 807, 808, 809, 810, 812, 813 };
int polyIds254[] = { 809, 810, 812, 813 };
int polyIds286[] = { 840 };
int polyIds287[] = {
    146, 147, 148, 149, 150, 301, 302, 303, 304, 348, 349, 350, 351, 352, 807,
    808, 812, 840,
};
int polyIds288[] = { 812 };
int polyIds321[] = {
    146, 148, 150, 151, 152, 153, 154, 155, 305, 306, 307, 353, 354, 839,
};
int polyIds322[] = { 839 };
int polyIds354[] = { 787 };
int polyIds355[] = {
    151, 152, 155, 156, 157, 158, 159, 160, 161, 162, 163, 403, 407, 412, 607,
    628, 629, 630, 631, 787,
};
int polyIds356[] = { 156, 407, 412, 607 };
int polyIds388[] = { 787 };
int polyIds389[] = { 156, 308, 407, 412, 607, 736, 737, 787 };
int polyIds390[] = { 156, 407, 412, 607, 799, 800 };
int polyIds423[] = { 156, 407, 412, 607 };
int polyIds424[] = { 156, 164, 166, 404, 405, 407, 412, 581, 607, 800 };
int polyIds458[] = {
    26, 27, 28, 164, 165, 166, 167, 404, 405, 406, 408, 409, 410, 411, 413, 414,
    415, 416, 417, 418, 542, 544, 572, 573, 574, 575, 576, 577, 578, 579, 580,
    581, 582, 583,
};
int polyIds459[] = { 575, 576, 580, 583 };
int polyIds492[] = { 575, 576, 580, 583 };
int polyIds493[] = {
    168, 169, 170, 171, 309, 575, 576, 580, 583, 738, 739, 740, 741, 742, 744,
    745, 748, 780, 781, 782, 783, 784, 785, 798,
};
int polyIds494[] = { 772 };
int polyIds495[] = { 772 };
int polyIds496[] = { 772 };
int polyIds497[] = { 772 };
int polyIds498[] = { 772 };
int polyIds499[] = { 772 };
int polyIds527[] = {
    740, 741, 743, 744, 745, 746, 747, 748, 749, 750, 751, 752, 753, 754, 755,
    756, 757, 758, 759, 760, 761, 762, 763, 764, 766, 777, 778, 779, 780, 781,
    782,
};
int polyIds528[] = {
    30, 172, 175, 419, 543, 761, 763, 764, 765, 766, 767, 768, 769, 770, 771,
    772, 775, 776, 777, 778, 779,
};
int polyIds529[] = { 371, 772 };
int polyIds530[] = { 772 };
int polyIds531[] = { 772 };
int polyIds532[] = { 772 };
int polyIds533[] = { 772 };
int polyIds561[] = { 773 };
int polyIds562[] = {
    29, 30, 31, 32, 33, 34, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182,
    183, 184, 185, 186, 310, 311, 312, 313, 419, 420, 543, 584, 585, 586, 587,
    588, 608, 615, 632, 633, 727, 732, 772, 773, 774,
};
int polyIds563[] = {
    35, 36, 37, 38, 39, 40, 41, 42, 43, 187, 188, 189, 314, 371, 421, 608, 615,
    634, 635, 727, 772,
};
int polyIds564[] = { 772 };
int polyIds565[] = { 772 };
int polyIds566[] = { 772 };
int polyIds567[] = { 772 };
int polyIds596[] = { 179, 313, 732, 794 };
int polyIds597[] = {
    39, 189, 315, 317, 421, 426, 427, 438, 451, 705, 706, 728, 729, 730, 731,
    797,
};
int polyIds598[] = { 797 };
int polyIds631[] = { 316, 317, 422, 423, 424, 425, 426, 427, 797 };
int polyIds632[] = { 422, 424, 425, 797 };
int polyIds665[] = { 422, 424, 425, 467 };
int polyIds666[] = {
    318, 319, 422, 424, 425, 428, 429, 430, 431, 439, 440, 449, 467,
};
int polyIds699[] = { 466 };
int polyIds700[] = {
    190, 191, 192, 193, 194, 320, 321, 322, 323, 432, 433, 434, 435, 436, 437,
    439, 440, 441, 442, 443, 444, 445, 446, 447, 448, 449, 450, 452, 453, 454,
    455, 459, 465, 466,
};
int polyIds701[] = { 448, 455, 459 };
int polyIds734[] = { 448, 455, 459, 464 };
int polyIds735[] = {
    195, 196, 197, 198, 199, 200, 201, 324, 325, 448, 455, 456, 457, 458, 459,
    461, 464,
};
int polyIds736[] = { 199, 200, 201, 636 };
int polyIds737[] = { 217, 636 };
int polyIds738[] = { 217 };
int polyIds739[] = { 217 };
int polyIds740[] = { 217 };
int polyIds768[] = { 464 };
int polyIds769[] = { 199, 200, 201, 464, 637 };
int polyIds770[] = {
    44, 45, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 326,
    460, 462, 463, 636, 637,
};
int polyIds771[] = { 217, 326, 462, 463, 636 };
int polyIds772[] = { 217, 639 };
int polyIds773[] = { 217, 639 };
int polyIds774[] = { 217, 719 };
int polyIds775[] = { 719 };
int polyIds802[] = { 725 };
int polyIds803[] = { 637, 725 };
int polyIds804[] = { 326, 462, 463, 637, 725 };
int polyIds805[] = {
    46, 47, 48, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 326,
    462, 463, 468, 469, 470, 640, 641, 642, 643, 723, 724, 725, 726, 788,
};
int polyIds806[] = { 217, 470, 639, 643, 644, 646, 648, 720, 721, 722, 723 };
int polyIds807[] = { 217, 639, 796 };
int polyIds808[] = { 217, 719 };
int polyIds809[] = { 719 };
int polyIds836[] = { 725 };
int polyIds837[] = { 725 };
int polyIds838[] = { 725 };
int polyIds839[] = { 643, 725 };
int polyIds840[] = {
    223, 224, 225, 226, 227, 228, 229, 230, 327, 328, 472, 473, 638, 639, 643,
    644, 645, 646, 647, 648, 649, 650, 720, 721,
};
int polyIds841[] = {
    61, 228, 231, 233, 234, 329, 330, 355, 356, 357, 358, 359, 471, 472, 473,
    474, 639, 793, 796,
};
int polyIds842[] = {
    52, 53, 55, 56, 57, 58, 59, 60, 61, 232, 233, 234, 235, 236, 237, 238, 240,
    241, 243, 244, 331, 332, 372, 651, 652, 719, 793, 795,
};
int polyIds843[] = { 719, 795 };
int polyIds844[] = { 795 };
int polyIds870[] = { 725 };
int polyIds871[] = { 725 };
int polyIds872[] = { 725 };
int polyIds873[] = { 725 };
int polyIds874[] = { 650 };
int polyIds875[] = {
    495, 496, 660, 667, 669, 670, 671, 672, 673, 674, 675, 676, 677, 678, 679,
    711, 712, 713, 789, 793,
};
int polyIds876[] = {
    53, 54, 237, 238, 239, 240, 241, 242, 243, 653, 654, 655, 656, 657, 658,
    659, 664, 665, 666, 667, 668, 669, 671, 672, 674, 711, 712, 713, 714, 715,
    716, 717, 718, 793, 795,
};
int polyIds877[] = { 795 };
int polyIds878[] = { 795 };
int polyIds908[] = { 650 };
int polyIds909[] = {
    660, 661, 662, 663, 678, 679, 686, 687, 688, 689, 707, 708, 709, 710, 711,
};
int polyIds910[] = { 710, 711 };
int polyIds943[] = {
    49, 50, 51, 62, 63, 64, 65, 476, 477, 478, 479, 480, 481, 482, 483, 484,
    485, 486, 487, 488, 680, 681, 682, 683, 684, 685, 688, 689, 690, 691, 692,
    707, 708, 790, 791, 792,
};
int polyIds944[] = { 62, 483, 484, 487, 704, 792 };
int polyIds945[] = { 792 };
int polyIds977[] = { 484, 485, 487, 693, 695, 701 };
int polyIds978[] = {
    66, 67, 68, 69, 70, 71, 72, 73, 74, 245, 246, 247, 248, 249, 250, 251, 252,
    484, 487, 489, 490, 491, 492, 493, 494, 497, 501, 503, 504, 693, 694, 695,
    696, 697, 698, 699, 700, 701, 702, 703, 704,
};
int polyIds1011[] = { 333, 334, 335, 336, 475, 500, 925 };
int polyIds1012[] = {
    66, 68, 75, 76, 77, 79, 82, 333, 335, 336, 498, 499, 500, 501, 502, 503,
    509, 510, 511, 916, 917, 918, 919, 920, 921, 922, 923, 924, 925,
};
int polyIds1013[] = {
    77, 78, 79, 80, 81, 82, 83, 360, 361, 362, 928, 929, 931, 933,
};
int polyIds1014[] = {
    83, 337, 338, 339, 340, 361, 362, 363, 364, 365, 366, 367, 505, 508, 926,
    930, 931, 932,
};
int polyIds1015[] = { 505, 506, 507, 508, 926, 927 };
int polyIds1016[] = { 506, 507, 927 };
int polyIds1017[] = { 506, 507, 927 };
int polyIds1045[] = { 333 };
int polyIds1046[] = { 333 };
int polyIds1047[] = { 928, 931 };
int polyIds1048[] = { 365, 505, 930, 931 };
int polyIds1049[] = { 505, 507 };
int polyIds1050[] = { 507 };
int polyIds1051[] = { 507 };
int polyIds1081[] = { 928, 931 };
int polyIds1082[] = { 931 };

AttrCell cells[34 * 34] = {
    {   /* [0] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [2] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds2,
    },
    {   /* [3] */
        /* count_0x00   */ 12,
        /* polyIds_0x04 */ polyIds3,
    },
    {   /* [4] */
        /* count_0x00   */ 8,
        /* polyIds_0x04 */ polyIds4,
    },
    {   /* [5] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds5,
    },
    {   /* [6] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [7] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [8] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [9] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [10] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [11] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [12] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [13] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [14] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [15] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [16] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [17] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [18] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [19] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [20] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [21] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [22] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [23] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [24] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [25] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [26] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [27] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [28] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [29] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [30] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [31] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [32] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [33] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [34] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [35] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [36] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds36,
    },
    {   /* [37] */
        /* count_0x00   */ 42,
        /* polyIds_0x04 */ polyIds37,
    },
    {   /* [38] */
        /* count_0x00   */ 66,
        /* polyIds_0x04 */ polyIds38,
    },
    {   /* [39] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds39,
    },
    {   /* [40] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds40,
    },
    {   /* [41] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [42] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [43] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [44] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [45] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [46] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [47] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [48] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [49] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [50] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [51] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [52] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [53] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [54] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [55] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [56] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [57] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [58] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [59] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [60] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [61] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [62] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [63] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [64] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [65] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [66] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [67] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [68] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [69] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [70] */
        /* count_0x00   */ 7,
        /* polyIds_0x04 */ polyIds70,
    },
    {   /* [71] */
        /* count_0x00   */ 11,
        /* polyIds_0x04 */ polyIds71,
    },
    {   /* [72] */
        /* count_0x00   */ 11,
        /* polyIds_0x04 */ polyIds72,
    },
    {   /* [73] */
        /* count_0x00   */ 29,
        /* polyIds_0x04 */ polyIds73,
    },
    {   /* [74] */
        /* count_0x00   */ 23,
        /* polyIds_0x04 */ polyIds74,
    },
    {   /* [75] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds75,
    },
    {   /* [76] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds76,
    },
    {   /* [77] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds77,
    },
    {   /* [78] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [79] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [80] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [81] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [82] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [83] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [84] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [85] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [86] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [87] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [88] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [89] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [90] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [91] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [92] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [93] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [94] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [95] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [96] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [97] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [98] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [99] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [100] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [101] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [102] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [103] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [104] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds104,
    },
    {   /* [105] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds105,
    },
    {   /* [106] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [107] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds107,
    },
    {   /* [108] */
        /* count_0x00   */ 15,
        /* polyIds_0x04 */ polyIds108,
    },
    {   /* [109] */
        /* count_0x00   */ 26,
        /* polyIds_0x04 */ polyIds109,
    },
    {   /* [110] */
        /* count_0x00   */ 29,
        /* polyIds_0x04 */ polyIds110,
    },
    {   /* [111] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds111,
    },
    {   /* [112] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds112,
    },
    {   /* [113] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds113,
    },
    {   /* [114] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [115] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [116] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds116,
    },
    {   /* [117] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [118] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [119] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [120] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [121] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [122] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [123] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [124] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [125] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [126] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [127] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [128] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [129] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [130] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [131] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [132] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [133] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [134] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [135] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [136] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [137] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [138] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [139] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [140] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [141] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [142] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [143] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds143,
    },
    {   /* [144] */
        /* count_0x00   */ 21,
        /* polyIds_0x04 */ polyIds144,
    },
    {   /* [145] */
        /* count_0x00   */ 21,
        /* polyIds_0x04 */ polyIds145,
    },
    {   /* [146] */
        /* count_0x00   */ 20,
        /* polyIds_0x04 */ polyIds146,
    },
    {   /* [147] */
        /* count_0x00   */ 16,
        /* polyIds_0x04 */ polyIds147,
    },
    {   /* [148] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds148,
    },
    {   /* [149] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [150] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds150,
    },
    {   /* [151] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [152] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds152,
    },
    {   /* [153] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [154] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [155] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [156] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [157] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [158] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [159] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [160] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [161] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [162] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [163] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [164] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [165] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [166] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [167] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [168] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [169] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [170] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [171] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [172] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [173] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [174] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [175] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [176] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [177] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds177,
    },
    {   /* [178] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds178,
    },
    {   /* [179] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds179,
    },
    {   /* [180] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds180,
    },
    {   /* [181] */
        /* count_0x00   */ 10,
        /* polyIds_0x04 */ polyIds181,
    },
    {   /* [182] */
        /* count_0x00   */ 24,
        /* polyIds_0x04 */ polyIds182,
    },
    {   /* [183] */
        /* count_0x00   */ 33,
        /* polyIds_0x04 */ polyIds183,
    },
    {   /* [184] */
        /* count_0x00   */ 23,
        /* polyIds_0x04 */ polyIds184,
    },
    {   /* [185] */
        /* count_0x00   */ 11,
        /* polyIds_0x04 */ polyIds185,
    },
    {   /* [186] */
        /* count_0x00   */ 32,
        /* polyIds_0x04 */ polyIds186,
    },
    {   /* [187] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [188] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [189] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [190] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [191] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [192] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [193] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [194] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [195] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [196] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [197] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [198] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [199] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [200] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [201] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [202] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [203] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [204] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [205] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [206] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [207] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [208] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [209] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [210] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [211] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [212] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [213] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds213,
    },
    {   /* [214] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [215] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [216] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds216,
    },
    {   /* [217] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds217,
    },
    {   /* [218] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [219] */
        /* count_0x00   */ 5,
        /* polyIds_0x04 */ polyIds219,
    },
    {   /* [220] */
        /* count_0x00   */ 10,
        /* polyIds_0x04 */ polyIds220,
    },
    {   /* [221] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [222] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [223] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [224] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [225] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [226] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [227] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [228] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [229] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [230] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [231] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [232] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [233] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [234] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [235] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [236] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [237] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [238] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [239] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [240] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [241] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [242] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [243] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [244] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [245] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [246] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [247] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [248] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [249] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [250] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [251] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [252] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [253] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds253,
    },
    {   /* [254] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds254,
    },
    {   /* [255] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [256] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [257] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [258] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [259] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [260] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [261] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [262] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [263] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [264] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [265] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [266] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [267] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [268] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [269] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [270] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [271] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [272] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [273] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [274] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [275] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [276] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [277] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [278] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [279] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [280] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [281] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [282] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [283] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [284] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [285] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [286] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds286,
    },
    {   /* [287] */
        /* count_0x00   */ 18,
        /* polyIds_0x04 */ polyIds287,
    },
    {   /* [288] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds288,
    },
    {   /* [289] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [290] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [291] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [292] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [293] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [294] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [295] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [296] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [297] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [298] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [299] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [300] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [301] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [302] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [303] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [304] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [305] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [306] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [307] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [308] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [309] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [310] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [311] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [312] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [313] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [314] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [315] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [316] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [317] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [318] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [319] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [320] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [321] */
        /* count_0x00   */ 14,
        /* polyIds_0x04 */ polyIds321,
    },
    {   /* [322] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds322,
    },
    {   /* [323] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [324] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [325] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [326] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [327] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [328] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [329] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [330] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [331] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [332] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [333] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [334] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [335] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [336] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [337] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [338] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [339] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [340] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [341] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [342] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [343] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [344] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [345] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [346] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [347] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [348] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [349] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [350] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [351] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [352] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [353] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [354] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds354,
    },
    {   /* [355] */
        /* count_0x00   */ 20,
        /* polyIds_0x04 */ polyIds355,
    },
    {   /* [356] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds356,
    },
    {   /* [357] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [358] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [359] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [360] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [361] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [362] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [363] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [364] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [365] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [366] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [367] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [368] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [369] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [370] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [371] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [372] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [373] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [374] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [375] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [376] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [377] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [378] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [379] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [380] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [381] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [382] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [383] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [384] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [385] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [386] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [387] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [388] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds388,
    },
    {   /* [389] */
        /* count_0x00   */ 8,
        /* polyIds_0x04 */ polyIds389,
    },
    {   /* [390] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds390,
    },
    {   /* [391] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [392] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [393] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [394] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [395] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [396] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [397] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [398] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [399] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [400] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [401] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [402] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [403] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [404] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [405] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [406] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [407] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [408] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [409] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [410] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [411] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [412] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [413] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [414] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [415] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [416] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [417] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [418] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [419] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [420] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [421] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [422] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [423] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds423,
    },
    {   /* [424] */
        /* count_0x00   */ 10,
        /* polyIds_0x04 */ polyIds424,
    },
    {   /* [425] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [426] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [427] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [428] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [429] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [430] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [431] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [432] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [433] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [434] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [435] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [436] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [437] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [438] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [439] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [440] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [441] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [442] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [443] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [444] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [445] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [446] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [447] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [448] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [449] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [450] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [451] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [452] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [453] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [454] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [455] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [456] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [457] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [458] */
        /* count_0x00   */ 34,
        /* polyIds_0x04 */ polyIds458,
    },
    {   /* [459] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds459,
    },
    {   /* [460] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [461] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [462] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [463] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [464] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [465] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [466] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [467] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [468] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [469] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [470] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [471] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [472] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [473] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [474] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [475] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [476] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [477] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [478] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [479] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [480] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [481] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [482] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [483] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [484] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [485] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [486] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [487] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [488] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [489] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [490] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [491] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [492] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds492,
    },
    {   /* [493] */
        /* count_0x00   */ 24,
        /* polyIds_0x04 */ polyIds493,
    },
    {   /* [494] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds494,
    },
    {   /* [495] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds495,
    },
    {   /* [496] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds496,
    },
    {   /* [497] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds497,
    },
    {   /* [498] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds498,
    },
    {   /* [499] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds499,
    },
    {   /* [500] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [501] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [502] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [503] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [504] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [505] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [506] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [507] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [508] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [509] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [510] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [511] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [512] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [513] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [514] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [515] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [516] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [517] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [518] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [519] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [520] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [521] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [522] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [523] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [524] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [525] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [526] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [527] */
        /* count_0x00   */ 31,
        /* polyIds_0x04 */ polyIds527,
    },
    {   /* [528] */
        /* count_0x00   */ 21,
        /* polyIds_0x04 */ polyIds528,
    },
    {   /* [529] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds529,
    },
    {   /* [530] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds530,
    },
    {   /* [531] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds531,
    },
    {   /* [532] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds532,
    },
    {   /* [533] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds533,
    },
    {   /* [534] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [535] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [536] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [537] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [538] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [539] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [540] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [541] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [542] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [543] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [544] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [545] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [546] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [547] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [548] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [549] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [550] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [551] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [552] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [553] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [554] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [555] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [556] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [557] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [558] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [559] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [560] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [561] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds561,
    },
    {   /* [562] */
        /* count_0x00   */ 41,
        /* polyIds_0x04 */ polyIds562,
    },
    {   /* [563] */
        /* count_0x00   */ 21,
        /* polyIds_0x04 */ polyIds563,
    },
    {   /* [564] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds564,
    },
    {   /* [565] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds565,
    },
    {   /* [566] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds566,
    },
    {   /* [567] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds567,
    },
    {   /* [568] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [569] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [570] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [571] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [572] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [573] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [574] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [575] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [576] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [577] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [578] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [579] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [580] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [581] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [582] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [583] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [584] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [585] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [586] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [587] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [588] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [589] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [590] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [591] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [592] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [593] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [594] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [595] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [596] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds596,
    },
    {   /* [597] */
        /* count_0x00   */ 16,
        /* polyIds_0x04 */ polyIds597,
    },
    {   /* [598] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds598,
    },
    {   /* [599] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [600] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [601] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [602] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [603] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [604] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [605] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [606] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [607] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [608] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [609] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [610] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [611] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [612] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [613] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [614] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [615] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [616] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [617] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [618] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [619] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [620] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [621] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [622] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [623] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [624] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [625] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [626] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [627] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [628] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [629] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [630] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [631] */
        /* count_0x00   */ 9,
        /* polyIds_0x04 */ polyIds631,
    },
    {   /* [632] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds632,
    },
    {   /* [633] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [634] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [635] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [636] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [637] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [638] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [639] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [640] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [641] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [642] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [643] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [644] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [645] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [646] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [647] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [648] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [649] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [650] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [651] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [652] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [653] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [654] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [655] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [656] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [657] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [658] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [659] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [660] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [661] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [662] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [663] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [664] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [665] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds665,
    },
    {   /* [666] */
        /* count_0x00   */ 13,
        /* polyIds_0x04 */ polyIds666,
    },
    {   /* [667] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [668] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [669] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [670] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [671] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [672] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [673] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [674] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [675] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [676] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [677] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [678] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [679] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [680] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [681] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [682] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [683] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [684] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [685] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [686] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [687] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [688] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [689] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [690] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [691] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [692] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [693] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [694] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [695] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [696] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [697] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [698] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [699] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds699,
    },
    {   /* [700] */
        /* count_0x00   */ 34,
        /* polyIds_0x04 */ polyIds700,
    },
    {   /* [701] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds701,
    },
    {   /* [702] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [703] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [704] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [705] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [706] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [707] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [708] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [709] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [710] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [711] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [712] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [713] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [714] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [715] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [716] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [717] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [718] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [719] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [720] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [721] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [722] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [723] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [724] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [725] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [726] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [727] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [728] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [729] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [730] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [731] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [732] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [733] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [734] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds734,
    },
    {   /* [735] */
        /* count_0x00   */ 17,
        /* polyIds_0x04 */ polyIds735,
    },
    {   /* [736] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds736,
    },
    {   /* [737] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds737,
    },
    {   /* [738] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds738,
    },
    {   /* [739] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds739,
    },
    {   /* [740] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds740,
    },
    {   /* [741] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [742] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [743] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [744] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [745] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [746] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [747] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [748] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [749] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [750] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [751] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [752] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [753] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [754] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [755] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [756] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [757] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [758] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [759] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [760] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [761] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [762] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [763] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [764] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [765] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [766] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [767] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [768] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds768,
    },
    {   /* [769] */
        /* count_0x00   */ 5,
        /* polyIds_0x04 */ polyIds769,
    },
    {   /* [770] */
        /* count_0x00   */ 20,
        /* polyIds_0x04 */ polyIds770,
    },
    {   /* [771] */
        /* count_0x00   */ 5,
        /* polyIds_0x04 */ polyIds771,
    },
    {   /* [772] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds772,
    },
    {   /* [773] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds773,
    },
    {   /* [774] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds774,
    },
    {   /* [775] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds775,
    },
    {   /* [776] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [777] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [778] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [779] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [780] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [781] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [782] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [783] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [784] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [785] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [786] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [787] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [788] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [789] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [790] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [791] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [792] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [793] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [794] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [795] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [796] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [797] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [798] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [799] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [800] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [801] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [802] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds802,
    },
    {   /* [803] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds803,
    },
    {   /* [804] */
        /* count_0x00   */ 5,
        /* polyIds_0x04 */ polyIds804,
    },
    {   /* [805] */
        /* count_0x00   */ 30,
        /* polyIds_0x04 */ polyIds805,
    },
    {   /* [806] */
        /* count_0x00   */ 11,
        /* polyIds_0x04 */ polyIds806,
    },
    {   /* [807] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds807,
    },
    {   /* [808] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds808,
    },
    {   /* [809] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds809,
    },
    {   /* [810] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [811] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [812] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [813] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [814] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [815] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [816] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [817] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [818] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [819] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [820] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [821] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [822] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [823] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [824] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [825] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [826] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [827] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [828] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [829] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [830] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [831] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [832] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [833] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [834] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [835] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [836] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds836,
    },
    {   /* [837] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds837,
    },
    {   /* [838] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds838,
    },
    {   /* [839] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds839,
    },
    {   /* [840] */
        /* count_0x00   */ 24,
        /* polyIds_0x04 */ polyIds840,
    },
    {   /* [841] */
        /* count_0x00   */ 19,
        /* polyIds_0x04 */ polyIds841,
    },
    {   /* [842] */
        /* count_0x00   */ 28,
        /* polyIds_0x04 */ polyIds842,
    },
    {   /* [843] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds843,
    },
    {   /* [844] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds844,
    },
    {   /* [845] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [846] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [847] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [848] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [849] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [850] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [851] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [852] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [853] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [854] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [855] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [856] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [857] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [858] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [859] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [860] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [861] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [862] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [863] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [864] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [865] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [866] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [867] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [868] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [869] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [870] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds870,
    },
    {   /* [871] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds871,
    },
    {   /* [872] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds872,
    },
    {   /* [873] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds873,
    },
    {   /* [874] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds874,
    },
    {   /* [875] */
        /* count_0x00   */ 20,
        /* polyIds_0x04 */ polyIds875,
    },
    {   /* [876] */
        /* count_0x00   */ 35,
        /* polyIds_0x04 */ polyIds876,
    },
    {   /* [877] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds877,
    },
    {   /* [878] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds878,
    },
    {   /* [879] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [880] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [881] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [882] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [883] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [884] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [885] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [886] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [887] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [888] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [889] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [890] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [891] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [892] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [893] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [894] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [895] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [896] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [897] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [898] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [899] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [900] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [901] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [902] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [903] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [904] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [905] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [906] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [907] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [908] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds908,
    },
    {   /* [909] */
        /* count_0x00   */ 15,
        /* polyIds_0x04 */ polyIds909,
    },
    {   /* [910] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds910,
    },
    {   /* [911] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [912] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [913] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [914] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [915] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [916] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [917] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [918] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [919] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [920] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [921] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [922] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [923] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [924] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [925] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [926] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [927] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [928] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [929] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [930] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [931] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [932] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [933] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [934] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [935] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [936] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [937] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [938] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [939] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [940] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [941] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [942] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [943] */
        /* count_0x00   */ 36,
        /* polyIds_0x04 */ polyIds943,
    },
    {   /* [944] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds944,
    },
    {   /* [945] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds945,
    },
    {   /* [946] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [947] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [948] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [949] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [950] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [951] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [952] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [953] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [954] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [955] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [956] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [957] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [958] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [959] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [960] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [961] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [962] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [963] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [964] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [965] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [966] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [967] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [968] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [969] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [970] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [971] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [972] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [973] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [974] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [975] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [976] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [977] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds977,
    },
    {   /* [978] */
        /* count_0x00   */ 41,
        /* polyIds_0x04 */ polyIds978,
    },
    {   /* [979] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [980] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [981] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [982] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [983] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [984] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [985] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [986] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [987] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [988] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [989] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [990] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [991] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [992] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [993] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [994] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [995] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [996] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [997] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [998] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [999] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1000] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1001] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1002] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1003] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1004] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1005] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1006] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1007] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1008] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1009] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1010] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1011] */
        /* count_0x00   */ 7,
        /* polyIds_0x04 */ polyIds1011,
    },
    {   /* [1012] */
        /* count_0x00   */ 29,
        /* polyIds_0x04 */ polyIds1012,
    },
    {   /* [1013] */
        /* count_0x00   */ 14,
        /* polyIds_0x04 */ polyIds1013,
    },
    {   /* [1014] */
        /* count_0x00   */ 18,
        /* polyIds_0x04 */ polyIds1014,
    },
    {   /* [1015] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds1015,
    },
    {   /* [1016] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds1016,
    },
    {   /* [1017] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds1017,
    },
    {   /* [1018] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1019] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1020] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1021] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1022] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1023] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1024] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1025] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1026] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1027] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1028] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1029] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1030] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1031] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1032] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1033] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1034] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1035] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1036] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1037] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1038] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1039] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1040] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1041] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1042] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1043] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1044] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1045] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds1045,
    },
    {   /* [1046] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds1046,
    },
    {   /* [1047] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds1047,
    },
    {   /* [1048] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds1048,
    },
    {   /* [1049] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds1049,
    },
    {   /* [1050] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds1050,
    },
    {   /* [1051] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds1051,
    },
    {   /* [1052] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1053] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1054] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1055] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1056] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1057] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1058] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1059] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1060] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1061] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1062] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1063] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1064] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1065] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1066] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1067] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1068] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1069] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1070] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1071] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1072] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1073] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1074] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1075] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1076] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1077] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1078] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1079] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1080] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1081] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds1081,
    },
    {   /* [1082] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds1082,
    },
    {   /* [1083] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1084] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1085] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1086] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1087] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1088] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1089] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1090] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1091] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1092] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1093] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1094] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1095] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1096] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1097] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1098] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1099] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1100] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1101] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1102] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1103] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1104] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1105] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1106] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1107] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1108] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1109] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1110] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1111] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1112] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1113] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1114] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1115] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1116] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1117] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1118] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1119] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1120] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1121] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1122] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1123] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1124] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1125] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1126] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1127] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1128] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1129] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1130] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1131] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1132] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1133] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1134] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1135] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1136] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1137] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1138] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1139] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1140] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1141] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1142] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1143] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1144] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1145] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1146] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1147] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1148] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1149] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1150] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1151] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1152] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1153] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1154] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1155] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
};

AttrVertex verts[] = {
    {   /* [0] */
        /* x, y, z */ 3781.8013f, -8.485985f, 4351.931f,
    },
    {   /* [1] */
        /* x, y, z */ 3781.8013f, -8.485985f, 4431.026f,
    },
    {   /* [2] */
        /* x, y, z */ 4069.227f, -8.485985f, 4748.023f,
    },
    {   /* [3] */
        /* x, y, z */ 4080.8247f, -8.485985f, 4748.2256f,
    },
    {   /* [4] */
        /* x, y, z */ 4175.015f, -8.485985f, 4658.673f,
    },
    {   /* [5] */
        /* x, y, z */ 4163.815f, -8.485985f, 4654.923f,
    },
    {   /* [6] */
        /* x, y, z */ 3872.025f, -8.485985f, 4640.31f,
    },
    {   /* [7] */
        /* x, y, z */ 3909.4187f, -8.485985f, 4644.24f,
    },
    {   /* [8] */
        /* x, y, z */ 3908.0896f, -8.485985f, 4296.881f,
    },
    {   /* [9] */
        /* x, y, z */ 3944.9631f, -8.485985f, 4306.054f,
    },
    {   /* [10] */
        /* x, y, z */ 4726.5093f, -8.485985f, 4496.7515f,
    },
    {   /* [11] */
        /* x, y, z */ 3990.8975f, -8.485985f, 4413.5693f,
    },
    {   /* [12] */
        /* x, y, z */ 4726.1255f, -8.485985f, 4474.755f,
    },
    {   /* [13] */
        /* x, y, z */ 3940.5864f, -8.485985f, 4378.3516f,
    },
    {   /* [14] */
        /* x, y, z */ 3937.8843f, -8.485985f, 4404.062f,
    },
    {   /* [15] */
        /* x, y, z */ 3934.392f, -8.485985f, 4406.6343f,
    },
    {   /* [16] */
        /* x, y, z */ 3895.7651f, -8.485985f, 4375.1465f,
    },
    {   /* [17] */
        /* x, y, z */ 3893.2708f, -8.485985f, 4403.1064f,
    },
    {   /* [18] */
        /* x, y, z */ 4072.2778f, -8.485985f, 4433.86f,
    },
    {   /* [19] */
        /* x, y, z */ 4074.6655f, -8.485985f, 4436.7227f,
    },
    {   /* [20] */
        /* x, y, z */ 4088.6104f, -8.485985f, 4437.932f,
    },
    {   /* [21] */
        /* x, y, z */ 4086.207f, -8.485985f, 4439.6f,
    },
    {   /* [22] */
        /* x, y, z */ 4304.614f, -8.485985f, 4469.1157f,
    },
    {   /* [23] */
        /* x, y, z */ 4310.4414f, -8.485985f, 4466.167f,
    },
    {   /* [24] */
        /* x, y, z */ 4321.8364f, -8.485985f, 4469.509f,
    },
    {   /* [25] */
        /* x, y, z */ 4307.202f, -8.485985f, 4494.6963f,
    },
    {   /* [26] */
        /* x, y, z */ 4294.621f, -8.485985f, 4491.5723f,
    },
    {   /* [27] */
        /* x, y, z */ 4325.4272f, -8.485985f, 4405.0215f,
    },
    {   /* [28] */
        /* x, y, z */ 4336.934f, -8.485985f, 4408.1143f,
    },
    {   /* [29] */
        /* x, y, z */ 4339.045f, -8.485985f, 4500.1704f,
    },
    {   /* [30] */
        /* x, y, z */ 4341.4194f, -8.485985f, 4478.2983f,
    },
    {   /* [31] */
        /* x, y, z */ 4368.061f, -8.485985f, 4503.0083f,
    },
    {   /* [32] */
        /* x, y, z */ 4367.3794f, -8.485985f, 4481.017f,
    },
    {   /* [33] */
        /* x, y, z */ 4289.9443f, -8.485985f, 4497.441f,
    },
    {   /* [34] */
        /* x, y, z */ 4302.5254f, -8.485985f, 4500.4707f,
    },
    {   /* [35] */
        /* x, y, z */ 4086.0967f, -8.485985f, 4445.9243f,
    },
    {   /* [36] */
        /* x, y, z */ 4074.5535f, -8.485985f, 4443.0947f,
    },
    {   /* [37] */
        /* x, y, z */ 4367.721f, -8.485985f, 4492.2095f,
    },
    {   /* [38] */
        /* x, y, z */ 4726.325f, -8.485985f, 4485.9395f,
    },
    {   /* [39] */
        /* x, y, z */ 3993.6494f, -8.485985f, 4402.755f,
    },
    {   /* [40] */
        /* x, y, z */ 4340.2144f, -8.485985f, 4489.4272f,
    },
    {   /* [41] */
        /* x, y, z */ 3992.2698f, -8.485985f, 4408.024f,
    },
    {   /* [42] */
        /* x, y, z */ 3938.9717f, -8.485985f, 4394.2417f,
    },
    {   /* [43] */
        /* x, y, z */ 3898.3418f, -8.485985f, 4389.604f,
    },
    {   /* [44] */
        /* x, y, z */ 3935.7573f, -8.485985f, 4393.6416f,
    },
    {   /* [45] */
        /* x, y, z */ 3898.3643f, -8.485985f, 4389.6094f,
    },
    {   /* [46] */
        /* x, y, z */ 3938.332f, -8.485985f, 4400.36f,
    },
    {   /* [47] */
        /* x, y, z */ 3939.7703f, -8.485985f, 4386.109f,
    },
    {   /* [48] */
        /* x, y, z */ 3935.0664f, -8.485985f, 4399.613f,
    },
    {   /* [49] */
        /* x, y, z */ 3897.8757f, -8.485985f, 4394.214f,
    },
    {   /* [50] */
        /* x, y, z */ 3901.1604f, -8.485985f, 4362.6343f,
    },
    {   /* [51] */
        /* x, y, z */ 3938.5696f, -8.485985f, 4366.5728f,
    },
    {   /* [52] */
        /* x, y, z */ 3927.8467f, -8.485985f, 4301.8857f,
    },
    {   /* [53] */
        /* x, y, z */ 3920.1106f, -8.485985f, 4364.668f,
    },
    {   /* [54] */
        /* x, y, z */ 3936.7876f, -8.485985f, 4383.8306f,
    },
    {   /* [55] */
        /* x, y, z */ 628.80695f, -0.85f, 238.79689f,
    },
    {   /* [56] */
        /* x, y, z */ 653.2519f, -0.85f, 233.03815f,
    },
    {   /* [57] */
        /* x, y, z */ 662.2565f, 0.0f, 259.2322f,
    },
    {   /* [58] */
        /* x, y, z */ 644.68646f, 0.0f, 272.4721f,
    },
    {   /* [59] */
        /* x, y, z */ 626.9f, -4.5f, 186.5f,
    },
    {   /* [60] */
        /* x, y, z */ 652.5f, -4.5f, 186.5f,
    },
    {   /* [61] */
        /* x, y, z */ 654.6892f, -0.25f, 242.85855f,
    },
    {   /* [62] */
        /* x, y, z */ 632.3648f, -0.25f, 251.11911f,
    },
    {   /* [63] */
        /* x, y, z */ 657.996f, -0.1f, 251.54517f,
    },
    {   /* [64] */
        /* x, y, z */ 637.9381f, -0.1f, 262.58826f,
    },
    {   /* [65] */
        /* x, y, z */ 652.51776f, 0.0f, 281.488f,
    },
    {   /* [66] */
        /* x, y, z */ 652.8268f, -2.0f, 220.81543f,
    },
    {   /* [67] */
        /* x, y, z */ 627.337f, -2.0f, 223.84993f,
    },
    {   /* [68] */
        /* x, y, z */ 678.5064f, 0.0f, 266.6472f,
    },
    {   /* [69] */
        /* x, y, z */ 687.5108f, -0.0125f, 270.9905f,
    },
    {   /* [70] */
        /* x, y, z */ 745.1344f, 0.0f, 355.12054f,
    },
    {   /* [71] */
        /* x, y, z */ 785.75916f, -4.5f, 182.38603f,
    },
    {   /* [72] */
        /* x, y, z */ 546.3625f, -1.5504f, 255.57489f,
    },
    {   /* [73] */
        /* x, y, z */ 545.5696f, -1.8309016f, 249.36743f,
    },
    {   /* [74] */
        /* x, y, z */ 582.3625f, -1.1452266f, 263.58438f,
    },
    {   /* [75] */
        /* x, y, z */ 581.5696f, -1.4257731f, 257.3583f,
    },
    {   /* [76] */
        /* x, y, z */ 380.95456f, -4.500132f, 139.37747f,
    },
    {   /* [77] */
        /* x, y, z */ 393.8177f, -4.5004888f, 180.65906f,
    },
    {   /* [78] */
        /* x, y, z */ 652.5f, -4.5f, 179.5f,
    },
    {   /* [79] */
        /* x, y, z */ 688.85394f, -4.5f, 152.3927f,
    },
    {   /* [80] */
        /* x, y, z */ 418.42908f, 0.0f, 297.55804f,
    },
    {   /* [81] */
        /* x, y, z */ 434.44308f, 0.0f, 530.7684f,
    },
    {   /* [82] */
        /* x, y, z */ 514.10114f, 0.0f, 531.0f,
    },
    {   /* [83] */
        /* x, y, z */ 735.3188f, -0.0017550831f, 350.55603f,
    },
    {   /* [84] */
        /* x, y, z */ 751.5897f, -0.0018775486f, 324.5228f,
    },
    {   /* [85] */
        /* x, y, z */ 731.0476f, -0.004565878f, 317.2743f,
    },
    {   /* [86] */
        /* x, y, z */ 760.8103f, -0.0005796267f, 329.0677f,
    },
    {   /* [87] */
        /* x, y, z */ 826.4524f, 0.0f, 216.55753f,
    },
    {   /* [88] */
        /* x, y, z */ 837.22723f, 0.0f, 220.74773f,
    },
    {   /* [89] */
        /* x, y, z */ 785.9955f, 0.0f, 307.2779f,
    },
    {   /* [90] */
        /* x, y, z */ 796.4618f, 0.0f, 311.88153f,
    },
    {   /* [91] */
        /* x, y, z */ 797.59686f, 0.0f, 319.04703f,
    },
    {   /* [92] */
        /* x, y, z */ 688.0935f, -0.008106522f, 303.28705f,
    },
    {   /* [93] */
        /* x, y, z */ 672.987f, -0.0060464563f, 301.11832f,
    },
    {   /* [94] */
        /* x, y, z */ 665.4286f, -0.0012441473f, 334.49063f,
    },
    {   /* [95] */
        /* x, y, z */ 675.1406f, -0.0030291749f, 332.42087f,
    },
    {   /* [96] */
        /* x, y, z */ 669.5134f, 0.0f, 266.81992f,
    },
    {   /* [97] */
        /* x, y, z */ 664.11176f, 0.0f, 296.09286f,
    },
    {   /* [98] */
        /* x, y, z */ 509.1963f, -2.1029747f, 243.3294f,
    },
    {   /* [99] */
        /* x, y, z */ 448.66174f, -2.6342478f, 231.53905f,
    },
    {   /* [100] */
        /* x, y, z */ 545.5617f, -1.8314235f, 249.35585f,
    },
    {   /* [101] */
        /* x, y, z */ 511.77396f, -2.1610281f, 242.04105f,
    },
    {   /* [102] */
        /* x, y, z */ 543.38416f, -1.4632431f, 257.52768f,
    },
    {   /* [103] */
        /* x, y, z */ 511.40286f, -1.7463721f, 251.24413f,
    },
    {   /* [104] */
        /* x, y, z */ 513.23584f, -1.6433054f, 253.53142f,
    },
    {   /* [105] */
        /* x, y, z */ 447.8385f, -2.3020153f, 238.91258f,
    },
    {   /* [106] */
        /* x, y, z */ 626.9f, -4.5f, 179.5f,
    },
    {   /* [107] */
        /* x, y, z */ 615.0665f, -4.5f, 169.22562f,
    },
    {   /* [108] */
        /* x, y, z */ 625.48413f, -4.5f, 171.74582f,
    },
    {   /* [109] */
        /* x, y, z */ 472.82788f, -4.5f, 4.529602f,
    },
    {   /* [110] */
        /* x, y, z */ 662.0206f, -4.5f, 113.38748f,
    },
    {   /* [111] */
        /* x, y, z */ 502.70856f, -4.5f, 4.529602f,
    },
    {   /* [112] */
        /* x, y, z */ 666.75f, -4.5f, 36.93886f,
    },
    {   /* [113] */
        /* x, y, z */ 551.4929f, 0.0f, 331.71802f,
    },
    {   /* [114] */
        /* x, y, z */ 551.5f, 0.0f, 321.7309f,
    },
    {   /* [115] */
        /* x, y, z */ 3870.2307f, -2.643781f, 3862.8582f,
    },
    {   /* [116] */
        /* x, y, z */ 3862.8782f, -2.643781f, 3863.719f,
    },
    {   /* [117] */
        /* x, y, z */ 3836.052f, -5.7309484f, 4086.2434f,
    },
    {   /* [118] */
        /* x, y, z */ 3825.5645f, -5.7309484f, 4080.7917f,
    },
    {   /* [119] */
        /* x, y, z */ 4096.5674f, -7.050145f, 4150.6226f,
    },
    {   /* [120] */
        /* x, y, z */ 4095.1436f, -7.050145f, 4158.698f,
    },
    {   /* [121] */
        /* x, y, z */ 2585.7683f, 0.0f, 2214.875f,
    },
    {   /* [122] */
        /* x, y, z */ 3859.1912f, 0.0f, 3495.882f,
    },
    {   /* [123] */
        /* x, y, z */ 3847.398f, 0.0f, 3496.287f,
    },
    {   /* [124] */
        /* x, y, z */ 3814.7769f, 0.0f, 3642.8745f,
    },
    {   /* [125] */
        /* x, y, z */ 3825.9036f, 0.0f, 3647.0889f,
    },
    {   /* [126] */
        /* x, y, z */ 1093.9188f, 0.0f, 509.20932f,
    },
    {   /* [127] */
        /* x, y, z */ 1104.7113f, 0.0f, 489.9042f,
    },
    {   /* [128] */
        /* x, y, z */ 1074.6809f, 0.0f, 502.72516f,
    },
    {   /* [129] */
        /* x, y, z */ 1256.6118f, 0.0f, 603.6229f,
    },
    {   /* [130] */
        /* x, y, z */ 996.9011f, 0.0f, 425.5123f,
    },
    {   /* [131] */
        /* x, y, z */ 984.49f, 0.0f, 447.9022f,
    },
    {   /* [132] */
        /* x, y, z */ 1269.023f, 0.0f, 581.2328f,
    },
    {   /* [133] */
        /* x, y, z */ 1087.219f, 0.0f, 480.27158f,
    },
    {   /* [134] */
        /* x, y, z */ 1060.9158f, 0.0f, 465.7918f,
    },
    {   /* [135] */
        /* x, y, z */ 1014.25525f, 0.0f, 464.3877f,
    },
    {   /* [136] */
        /* x, y, z */ 1048.5059f, 0.0f, 488.1807f,
    },
    {   /* [137] */
        /* x, y, z */ 1026.6665f, 0.0f, 441.99792f,
    },
    {   /* [138] */
        /* x, y, z */ 1406.4818f, 0.0f, 682.3158f,
    },
    {   /* [139] */
        /* x, y, z */ 1415.3269f, 0.0f, 662.172f,
    },
    {   /* [140] */
        /* x, y, z */ 1436.8623f, 0.0f, 695.29626f,
    },
    {   /* [141] */
        /* x, y, z */ 1441.7985f, 0.0f, 673.8539f,
    },
    {   /* [142] */
        /* x, y, z */ 4179.579f, 0.0f, 3825.3384f,
    },
    {   /* [143] */
        /* x, y, z */ 4201.1865f, 0.0f, 3775.8167f,
    },
    {   /* [144] */
        /* x, y, z */ 2614.2817f, 0.0f, 2195.2988f,
    },
    {   /* [145] */
        /* x, y, z */ 2636.3623f, 0.0f, 2223.3564f,
    },
    {   /* [146] */
        /* x, y, z */ 2618.2153f, 0.0f, 2252.9827f,
    },
    {   /* [147] */
        /* x, y, z */ 2973.3423f, 0.0f, 2658.2478f,
    },
    {   /* [148] */
        /* x, y, z */ 2952.058f, 0.0f, 2663.8552f,
    },
    {   /* [149] */
        /* x, y, z */ 2979.2456f, 0.0f, 2684.3728f,
    },
    {   /* [150] */
        /* x, y, z */ 2957.5325f, 0.0f, 2687.9536f,
    },
    {   /* [151] */
        /* x, y, z */ 3419.1685f, 0.0f, 3397.632f,
    },
    {   /* [152] */
        /* x, y, z */ 3398.0037f, 0.0f, 3415.696f,
    },
    {   /* [153] */
        /* x, y, z */ 3665.11f, 0.0f, 3592.9624f,
    },
    {   /* [154] */
        /* x, y, z */ 3657.6248f, 0.0f, 3613.6624f,
    },
    {   /* [155] */
        /* x, y, z */ 907.2893f, 0.0f, 189.54378f,
    },
    {   /* [156] */
        /* x, y, z */ 913.9402f, 0.0f, 192.78767f,
    },
    {   /* [157] */
        /* x, y, z */ 797.3507f, 0.0f, 477.4209f,
    },
    {   /* [158] */
        /* x, y, z */ 804.3478f, 0.0f, 479.82983f,
    },
    {   /* [159] */
        /* x, y, z */ 1014.04095f, 0.0f, 247.75275f,
    },
    {   /* [160] */
        /* x, y, z */ 1019.43384f, 0.0f, 250.38312f,
    },
    {   /* [161] */
        /* x, y, z */ 857.0459f, 0.0f, 509.6848f,
    },
    {   /* [162] */
        /* x, y, z */ 863.45447f, 0.0f, 513.385f,
    },
    {   /* [163] */
        /* x, y, z */ 1394.4512f, 0.0f, 404.99692f,
    },
    {   /* [164] */
        /* x, y, z */ 1400.9233f, 0.0f, 408.58444f,
    },
    {   /* [165] */
        /* x, y, z */ 1170.7744f, 0.0f, 797.2709f,
    },
    {   /* [166] */
        /* x, y, z */ 1180.9937f, 0.0f, 803.171f,
    },
    {   /* [167] */
        /* x, y, z */ 1485.6573f, 0.0f, 373.8701f,
    },
    {   /* [168] */
        /* x, y, z */ 1497.4573f, 0.0f, 373.8701f,
    },
    {   /* [169] */
        /* x, y, z */ 1485.6573f, 0.0f, 970.1572f,
    },
    {   /* [170] */
        /* x, y, z */ 1497.4573f, 0.0f, 970.1572f,
    },
    {   /* [171] */
        /* x, y, z */ 1721.6198f, 0.0f, 469.95297f,
    },
    {   /* [172] */
        /* x, y, z */ 1732.7704f, 0.0f, 473.1505f,
    },
    {   /* [173] */
        /* x, y, z */ 1612.2347f, 0.0f, 858.5094f,
    },
    {   /* [174] */
        /* x, y, z */ 1620.1171f, 0.0f, 860.76965f,
    },
    {   /* [175] */
        /* x, y, z */ 2528.1475f, 0.0f, 835.5585f,
    },
    {   /* [176] */
        /* x, y, z */ 2528.6501f, 0.0f, 829.57947f,
    },
    {   /* [177] */
        /* x, y, z */ 2284.6726f, 0.0f, 863.3788f,
    },
    {   /* [178] */
        /* x, y, z */ 2285.1956f, 0.0f, 869.35583f,
    },
    {   /* [179] */
        /* x, y, z */ 2241.2595f, 0.0f, 1585.731f,
    },
    {   /* [180] */
        /* x, y, z */ 2304.809f, 0.0f, 1673.9438f,
    },
    {   /* [181] */
        /* x, y, z */ 2861.0073f, 0.0f, 2646.0442f,
    },
    {   /* [182] */
        /* x, y, z */ 2858.4165f, 0.0f, 2637.0083f,
    },
    {   /* [183] */
        /* x, y, z */ 3054.1626f, 0.0f, 2692.9937f,
    },
    {   /* [184] */
        /* x, y, z */ 3053.4146f, 0.0f, 2681.3152f,
    },
    {   /* [185] */
        /* x, y, z */ 3511.098f, 0.0f, 3194.8389f,
    },
    {   /* [186] */
        /* x, y, z */ 3520.682f, 0.0f, 3201.5498f,
    },
    {   /* [187] */
        /* x, y, z */ 3287.5908f, 0.0f, 3531.2512f,
    },
    {   /* [188] */
        /* x, y, z */ 3280.7927f, 0.0f, 3526.6658f,
    },
    {   /* [189] */
        /* x, y, z */ 3751.5398f, 0.0f, 3353.6345f,
    },
    {   /* [190] */
        /* x, y, z */ 3763.2751f, 0.0f, 3354.868f,
    },
    {   /* [191] */
        /* x, y, z */ 3687.5017f, 0.0f, 3946.737f,
    },
    {   /* [192] */
        /* x, y, z */ 3699.2373f, 0.0f, 3947.9705f,
    },
    {   /* [193] */
        /* x, y, z */ 3879.475f, 0.0f, 3780.204f,
    },
    {   /* [194] */
        /* x, y, z */ 3888.5957f, 0.0f, 3782.4778f,
    },
    {   /* [195] */
        /* x, y, z */ 3879.1716f, -4.530951f, 4015.0786f,
    },
    {   /* [196] */
        /* x, y, z */ 3845.5674f, -4.530951f, 4015.7769f,
    },
    {   /* [197] */
        /* x, y, z */ 3936.06f, -8.485985f, 4219.918f,
    },
    {   /* [198] */
        /* x, y, z */ 3902.8367f, -8.485985f, 4226.811f,
    },
    {   /* [199] */
        /* x, y, z */ 3945.8003f, -8.485985f, 4249.7437f,
    },
    {   /* [200] */
        /* x, y, z */ 3911.4414f, -8.485985f, 4256.226f,
    },
    {   /* [201] */
        /* x, y, z */ 1076.2761f, 0.0f, 425.43002f,
    },
    {   /* [202] */
        /* x, y, z */ 1053.8859f, 0.0f, 413.0189f,
    },
    {   /* [203] */
        /* x, y, z */ 1038.4032f, 0.0f, 441.0045f,
    },
    {   /* [204] */
        /* x, y, z */ 999.3473f, 0.0f, 503.98257f,
    },
    {   /* [205] */
        /* x, y, z */ 1021.7377f, 0.0f, 516.3937f,
    },
    {   /* [206] */
        /* x, y, z */ 1014.8623f, 0.0f, 475.96445f,
    },
    {   /* [207] */
        /* x, y, z */ 842.9868f, 0.0f, 338.27206f,
    },
    {   /* [208] */
        /* x, y, z */ 834.20386f, 0.0f, 370.4531f,
    },
    {   /* [209] */
        /* x, y, z */ 840.75073f, 0.0f, 374.08176f,
    },
    {   /* [210] */
        /* x, y, z */ 912.39246f, 0.0f, 413.82126f,
    },
    {   /* [211] */
        /* x, y, z */ 918.8627f, 0.0f, 417.4155f,
    },
    {   /* [212] */
        /* x, y, z */ 948.11426f, 0.0f, 396.60983f,
    },
    {   /* [213] */
        /* x, y, z */ 942.86206f, 0.0f, 393.69186f,
    },
    {   /* [214] */
        /* x, y, z */ 1149.1975f, 0.0f, 508.31287f,
    },
    {   /* [215] */
        /* x, y, z */ 1156.4025f, 0.0f, 512.26447f,
    },
    {   /* [216] */
        /* x, y, z */ 1292.7574f, 0.0f, 588.4352f,
    },
    {   /* [217] */
        /* x, y, z */ 1299.2291f, 0.0f, 592.016f,
    },
    {   /* [218] */
        /* x, y, z */ 1275.497f, 0.0f, 615.8866f,
    },
    {   /* [219] */
        /* x, y, z */ 1285.8157f, 0.0f, 621.6139f,
    },
    {   /* [220] */
        /* x, y, z */ 1485.9199f, 0.0f, 676.68427f,
    },
    {   /* [221] */
        /* x, y, z */ 1497.715f, 0.0f, 679.6147f,
    },
    {   /* [222] */
        /* x, y, z */ 1485.5741f, 0.0f, 713.96484f,
    },
    {   /* [223] */
        /* x, y, z */ 1497.3698f, 0.0f, 716.897f,
    },
    {   /* [224] */
        /* x, y, z */ 1649.859f, 0.0f, 720.2123f,
    },
    {   /* [225] */
        /* x, y, z */ 1661.1243f, 0.0f, 723.00854f,
    },
    {   /* [226] */
        /* x, y, z */ 1642.819f, 0.0f, 751.849f,
    },
    {   /* [227] */
        /* x, y, z */ 1650.784f, 0.0f, 753.8209f,
    },
    {   /* [228] */
        /* x, y, z */ 1861.4532f, 0.0f, 772.7938f,
    },
    {   /* [229] */
        /* x, y, z */ 1850.0005f, 0.0f, 769.9525f,
    },
    {   /* [230] */
        /* x, y, z */ 1842.5006f, 0.0f, 801.4739f,
    },
    {   /* [231] */
        /* x, y, z */ 1853.9528f, 0.0f, 804.3017f,
    },
    {   /* [232] */
        /* x, y, z */ 2501.242f, 0.0f, 802.8129f,
    },
    {   /* [233] */
        /* x, y, z */ 2497.0269f, 0.0f, 765.92065f,
    },
    {   /* [234] */
        /* x, y, z */ 2364.019f, 0.0f, 777.6741f,
    },
    {   /* [235] */
        /* x, y, z */ 2368.2214f, 0.0f, 815.1394f,
    },
    {   /* [236] */
        /* x, y, z */ 2444.1604f, 0.0f, 684.98627f,
    },
    {   /* [237] */
        /* x, y, z */ 2418.5762f, 0.0f, 684.0927f,
    },
    {   /* [238] */
        /* x, y, z */ 2400.4834f, 0.0f, 1044.7214f,
    },
    {   /* [239] */
        /* x, y, z */ 2422.47f, 0.0f, 1045.4893f,
    },
    {   /* [240] */
        /* x, y, z */ 2397.5835f, 0.0f, 1024.6079f,
    },
    {   /* [241] */
        /* x, y, z */ 2423.168f, 0.0f, 1025.5015f,
    },
    {   /* [242] */
        /* x, y, z */ 2415.603f, 0.0f, 766.65576f,
    },
    {   /* [243] */
        /* x, y, z */ 2441.2085f, 0.0f, 766.947f,
    },
    {   /* [244] */
        /* x, y, z */ 2410.2524f, 0.0f, 817.2861f,
    },
    {   /* [245] */
        /* x, y, z */ 2435.8572f, 0.0f, 816.91626f,
    },
    {   /* [246] */
        /* x, y, z */ 2409.655f, 0.0f, 1178.5803f,
    },
    {   /* [247] */
        /* x, y, z */ 2387.817f, 0.0f, 1175.9165f,
    },
    {   /* [248] */
        /* x, y, z */ 2394.958f, 0.0f, 1227.5116f,
    },
    {   /* [249] */
        /* x, y, z */ 2373.445f, 0.0f, 1222.888f,
    },
    {   /* [250] */
        /* x, y, z */ 2174.7039f, 0.0f, 543.6382f,
    },
    {   /* [251] */
        /* x, y, z */ 2180.6956f, 0.0f, 543.3242f,
    },
    {   /* [252] */
        /* x, y, z */ 2190.6143f, 0.0f, 795.01245f,
    },
    {   /* [253] */
        /* x, y, z */ 2196.5962f, 0.0f, 794.3413f,
    },
    {   /* [254] */
        /* x, y, z */ 2597.4534f, 0.0f, 2462.278f,
    },
    {   /* [255] */
        /* x, y, z */ 2612.1448f, 0.0f, 2496.8892f,
    },
    {   /* [256] */
        /* x, y, z */ 3579.6462f, 0.0f, 2135.3813f,
    },
    {   /* [257] */
        /* x, y, z */ 3566.7864f, 0.0f, 2100.0488f,
    },
    {   /* [258] */
        /* x, y, z */ 2738.5615f, 0.0f, 2332.7798f,
    },
    {   /* [259] */
        /* x, y, z */ 2703.6995f, 0.0f, 2346.865f,
    },
    {   /* [260] */
        /* x, y, z */ 2746.0537f, 0.0f, 2351.3235f,
    },
    {   /* [261] */
        /* x, y, z */ 2711.1917f, 0.0f, 2365.4087f,
    },
    {   /* [262] */
        /* x, y, z */ 2932.9312f, 0.0f, 2615.3516f,
    },
    {   /* [263] */
        /* x, y, z */ 2935.8418f, 0.0f, 2624.2957f,
    },
    {   /* [264] */
        /* x, y, z */ 2984.2278f, 0.0f, 2694.042f,
    },
    {   /* [265] */
        /* x, y, z */ 2986.2727f, 0.0f, 2705.5427f,
    },
    {   /* [266] */
        /* x, y, z */ 1252.1486f, 0.0f, 510.5412f,
    },
    {   /* [267] */
        /* x, y, z */ 1210.8969f, 0.0f, 503.3102f,
    },
    {   /* [268] */
        /* x, y, z */ 2028.8009f, -0.25f, 766.93677f,
    },
    {   /* [269] */
        /* x, y, z */ 2003.857f, -0.25f, 772.6958f,
    },
    {   /* [270] */
        /* x, y, z */ 2006.8829f, -0.25f, 905.7119f,
    },
    {   /* [271] */
        /* x, y, z */ 2032.483f, -0.25f, 905.7119f,
    },
    {   /* [272] */
        /* x, y, z */ 1956.4158f, -0.25f, 876.13525f,
    },
    {   /* [273] */
        /* x, y, z */ 2787.7957f, 0.0f, 2609.0007f,
    },
    {   /* [274] */
        /* x, y, z */ 2839.1729f, 0.0f, 2646.1636f,
    },
    {   /* [275] */
        /* x, y, z */ 2860.0996f, 0.0f, 2504.363f,
    },
    {   /* [276] */
        /* x, y, z */ 2785.3875f, 0.0f, 2560.729f,
    },
    {   /* [277] */
        /* x, y, z */ 2882.7688f, 0.0f, 2496.4077f,
    },
    {   /* [278] */
        /* x, y, z */ 2895.186f, 0.0f, 2488.8867f,
    },
    {   /* [279] */
        /* x, y, z */ 2891.1785f, 0.0f, 2520.8206f,
    },
    {   /* [280] */
        /* x, y, z */ 836.50854f, 0.0f, 334.6661f,
    },
    {   /* [281] */
        /* x, y, z */ 847.099f, 0.0f, 371.6555f,
    },
    {   /* [282] */
        /* x, y, z */ 2410.612f, 0.0f, 772.44824f,
    },
    {   /* [283] */
        /* x, y, z */ 2446.2712f, 0.0f, 771.6138f,
    },
    {   /* [284] */
        /* x, y, z */ 2405.4905f, 0.0f, 810.9612f,
    },
    {   /* [285] */
        /* x, y, z */ 2441.0615f, 0.0f, 810.1345f,
    },
    {   /* [286] */
        /* x, y, z */ 2303.4856f, 0.0f, 1596.5676f,
    },
    {   /* [287] */
        /* x, y, z */ 2308.412f, 0.0f, 1593.0312f,
    },
    {   /* [288] */
        /* x, y, z */ 2315.6113f, 0.0f, 1617.9333f,
    },
    {   /* [289] */
        /* x, y, z */ 2724.7627f, 0.0f, 2407.8223f,
    },
    {   /* [290] */
        /* x, y, z */ 2765.8843f, 0.0f, 2391.5305f,
    },
    {   /* [291] */
        /* x, y, z */ 2778.8555f, 0.0f, 2426.8296f,
    },
    {   /* [292] */
        /* x, y, z */ 2734.5356f, 0.0f, 2444.521f,
    },
    {   /* [293] */
        /* x, y, z */ 2821.4492f, 0.0f, 2549.3848f,
    },
    {   /* [294] */
        /* x, y, z */ 2934.899f, 0.0f, 2611.0645f,
    },
    {   /* [295] */
        /* x, y, z */ 2940.101f, 0.0f, 2627.0374f,
    },
    {   /* [296] */
        /* x, y, z */ 3372.054f, 0.0f, 3391.4424f,
    },
    {   /* [297] */
        /* x, y, z */ 3376.4465f, 0.0f, 3399.4058f,
    },
    {   /* [298] */
        /* x, y, z */ 3371.4243f, 0.0f, 3386.594f,
    },
    {   /* [299] */
        /* x, y, z */ 3388.5168f, 0.0f, 3369.658f,
    },
    {   /* [300] */
        /* x, y, z */ 3384.2278f, 0.0f, 3370.031f,
    },
    {   /* [301] */
        /* x, y, z */ 3401.529f, 0.0f, 3380.4995f,
    },
    {   /* [302] */
        /* x, y, z */ 3399.625f, 0.0f, 3374.5798f,
    },
    {   /* [303] */
        /* x, y, z */ 3923.0854f, 0.0f, 3250.9712f,
    },
    {   /* [304] */
        /* x, y, z */ 3049.1362f, 0.0f, 3727.5952f,
    },
    {   /* [305] */
        /* x, y, z */ 3901.0408f, 0.0f, 3215.6924f,
    },
    {   /* [306] */
        /* x, y, z */ 3069.9363f, 0.0f, 3763.6218f,
    },
    {   /* [307] */
        /* x, y, z */ 3553.9998f, 0.0f, 3554.9468f,
    },
    {   /* [308] */
        /* x, y, z */ 3565.3306f, 0.0f, 3536.089f,
    },
    {   /* [309] */
        /* x, y, z */ 3535.0022f, 0.0f, 3547.732f,
    },
    {   /* [310] */
        /* x, y, z */ 3548.1873f, 0.0f, 3525.7883f,
    },
    {   /* [311] */
        /* x, y, z */ 3460.3384f, 0.0f, 3485.4739f,
    },
    {   /* [312] */
        /* x, y, z */ 3459.5637f, 0.0f, 3490.7507f,
    },
    {   /* [313] */
        /* x, y, z */ 3484.7305f, 0.0f, 3470.9622f,
    },
    {   /* [314] */
        /* x, y, z */ 3489.9954f, 0.0f, 3525.9565f,
    },
    {   /* [315] */
        /* x, y, z */ 3519.1396f, 0.0f, 3508.3347f,
    },
    {   /* [316] */
        /* x, y, z */ 3499.5447f, 0.0f, 3530.16f,
    },
    {   /* [317] */
        /* x, y, z */ 3641.189f, 0.0f, 3581.6694f,
    },
    {   /* [318] */
        /* x, y, z */ 3630.1694f, 0.0f, 3600.714f,
    },
    {   /* [319] */
        /* x, y, z */ 3735.984f, 0.0f, 3614.636f,
    },
    {   /* [320] */
        /* x, y, z */ 3724.5337f, 0.0f, 3610.5803f,
    },
    {   /* [321] */
        /* x, y, z */ 3720.996f, 0.0f, 3612.7288f,
    },
    {   /* [322] */
        /* x, y, z */ 3738.5762f, 0.0f, 3618.948f,
    },
    {   /* [323] */
        /* x, y, z */ 3719.8416f, 0.0f, 3639.044f,
    },
    {   /* [324] */
        /* x, y, z */ 3731.2827f, 0.0f, 3643.0776f,
    },
    {   /* [325] */
        /* x, y, z */ 3717.181f, 0.0f, 3634.731f,
    },
    {   /* [326] */
        /* x, y, z */ 3734.788f, 0.0f, 3640.9465f,
    },
    {   /* [327] */
        /* x, y, z */ 3903.478f, 0.0f, 3707.8257f,
    },
    {   /* [328] */
        /* x, y, z */ 3912.3367f, 0.0f, 3711.1514f,
    },
    {   /* [329] */
        /* x, y, z */ 3901.2292f, 0.0f, 3703.5525f,
    },
    {   /* [330] */
        /* x, y, z */ 3915.9724f, 0.0f, 3709.1355f,
    },
    {   /* [331] */
        /* x, y, z */ 4049.0078f, 0.0f, 3337.1616f,
    },
    {   /* [332] */
        /* x, y, z */ 4085.7861f, 0.0f, 3344.9792f,
    },
    {   /* [333] */
        /* x, y, z */ 3863.013f, -2.643781f, 3904.8809f,
    },
    {   /* [334] */
        /* x, y, z */ 3934.6978f, -0.5f, 3775.8691f,
    },
    {   /* [335] */
        /* x, y, z */ 3966.2314f, -0.5f, 3796.3477f,
    },
    {   /* [336] */
        /* x, y, z */ 3900.5205f, -2.643781f, 3907.504f,
    },
    {   /* [337] */
        /* x, y, z */ 3945.5906f, 0.0f, 3759.0957f,
    },
    {   /* [338] */
        /* x, y, z */ 3977.1243f, 0.0f, 3779.574f,
    },
    {   /* [339] */
        /* x, y, z */ 3963.7358f, 0.0f, 3731.1543f,
    },
    {   /* [340] */
        /* x, y, z */ 4004.5679f, 0.0f, 3743.1907f,
    },
    {   /* [341] */
        /* x, y, z */ 3999.7368f, 0.0f, 3744.754f,
    },
    {   /* [342] */
        /* x, y, z */ 4006.6624f, 0.0f, 3717.2268f,
    },
    {   /* [343] */
        /* x, y, z */ 4009.0632f, 0.0f, 3721.5452f,
    },
    {   /* [344] */
        /* x, y, z */ 3992.3352f, -8.485985f, 4285.4126f,
    },
    {   /* [345] */
        /* x, y, z */ 3851.1665f, -8.485985f, 4276.903f,
    },
    {   /* [346] */
        /* x, y, z */ 3985.0884f, -8.485985f, 4312.4585f,
    },
    {   /* [347] */
        /* x, y, z */ 3858.4133f, -8.485985f, 4249.857f,
    },
    {   /* [348] */
        /* x, y, z */ 3912.2056f, -8.485985f, 4260.309f,
    },
    {   /* [349] */
        /* x, y, z */ 3908.2131f, -8.485985f, 4263.5845f,
    },
    {   /* [350] */
        /* x, y, z */ 3904.5037f, -8.485985f, 4291.578f,
    },
    {   /* [351] */
        /* x, y, z */ 3948.99f, -8.485985f, 4269.4507f,
    },
    {   /* [352] */
        /* x, y, z */ 3954.2542f, -8.485985f, 4275.215f,
    },
    {   /* [353] */
        /* x, y, z */ 3949.4177f, -8.485985f, 4302.901f,
    },
    {   /* [354] */
        /* x, y, z */ 2689.5923f, 0.0f, 2311.877f,
    },
    {   /* [355] */
        /* x, y, z */ 2724.1765f, 0.0f, 2297.1755f,
    },
    {   /* [356] */
        /* x, y, z */ 2679.9275f, 0.0f, 2294.5276f,
    },
    {   /* [357] */
        /* x, y, z */ 2705.5369f, 0.0f, 2266.9915f,
    },
    {   /* [358] */
        /* x, y, z */ 2665.6365f, 0.0f, 2282.5007f,
    },
    {   /* [359] */
        /* x, y, z */ 2681.5115f, 0.0f, 2248.376f,
    },
    {   /* [360] */
        /* x, y, z */ 2647.799f, 0.0f, 2273.3826f,
    },
    {   /* [361] */
        /* x, y, z */ 2663.5054f, 0.0f, 2239.2014f,
    },
    {   /* [362] */
        /* x, y, z */ 2498.5168f, 0.0f, 1934.4404f,
    },
    {   /* [363] */
        /* x, y, z */ 2467.5908f, 0.0f, 1949.2775f,
    },
    {   /* [364] */
        /* x, y, z */ 1421.5566f, 0.0f, 689.4713f,
    },
    {   /* [365] */
        /* x, y, z */ 1428.9325f, 0.0f, 668.8961f,
    },
    {   /* [366] */
        /* x, y, z */ 2630.0527f, 0.0f, 2217.568f,
    },
    {   /* [367] */
        /* x, y, z */ 2608.5464f, 0.0f, 2244.4067f,
    },
    {   /* [368] */
        /* x, y, z */ 2632.2288f, 0.0f, 2263.839f,
    },
    {   /* [369] */
        /* x, y, z */ 2649.6975f, 0.0f, 2232.2659f,
    },
    {   /* [370] */
        /* x, y, z */ 2673.3381f, 0.0f, 2287.523f,
    },
    {   /* [371] */
        /* x, y, z */ 2694.1125f, 0.0f, 2256.7356f,
    },
    {   /* [372] */
        /* x, y, z */ 2685.2676f, 0.0f, 2302.7097f,
    },
    {   /* [373] */
        /* x, y, z */ 2715.548f, 0.0f, 2281.9417f,
    },
    {   /* [374] */
        /* x, y, z */ 2976.468f, 0.0f, 2670.4395f,
    },
    {   /* [375] */
        /* x, y, z */ 2955.0674f, 0.0f, 2675.469f,
    },
    {   /* [376] */
        /* x, y, z */ 3653.159f, 0.0f, 3587.9172f,
    },
    {   /* [377] */
        /* x, y, z */ 3643.6855f, 0.0f, 3607.685f,
    },
    {   /* [378] */
        /* x, y, z */ 3923.3005f, -2.3792982f, 3858.551f,
    },
    {   /* [379] */
        /* x, y, z */ 3889.3674f, -2.3792982f, 3842.3284f,
    },
    {   /* [380] */
        /* x, y, z */ 3914.3806f, -2.643781f, 3873.5173f,
    },
    {   /* [381] */
        /* x, y, z */ 3879.2031f, -2.643781f, 3860.2395f,
    },
    {   /* [382] */
        /* x, y, z */ 3878.5266f, -6.0309496f, 4079.5378f,
    },
    {   /* [383] */
        /* x, y, z */ 3843.6946f, -6.0309496f, 4087.9924f,
    },
    {   /* [384] */
        /* x, y, z */ 3942.225f, -8.485985f, 4234.705f,
    },
    {   /* [385] */
        /* x, y, z */ 3908.5347f, -8.485985f, 4241.7974f,
    },
    {   /* [386] */
        /* x, y, z */ 2156.506f, 0.0f, 1228.3269f,
    },
    {   /* [387] */
        /* x, y, z */ 2156.9248f, 0.0f, 1222.3416f,
    },
    {   /* [388] */
        /* x, y, z */ 2525.64f, 0.0f, 1438.7726f,
    },
    {   /* [389] */
        /* x, y, z */ 2523.8462f, 0.0f, 1447.9999f,
    },
    {   /* [390] */
        /* x, y, z */ 2366.7144f, 0.0f, 1236.9943f,
    },
    {   /* [391] */
        /* x, y, z */ 2365.6711f, 0.0f, 1242.9551f,
    },
    {   /* [392] */
        /* x, y, z */ 2367.8022f, 0.0f, 1408.0868f,
    },
    {   /* [393] */
        /* x, y, z */ 2366.2002f, 0.0f, 1417.355f,
    },
    {   /* [394] */
        /* x, y, z */ 2403.8196f, 0.0f, 853.37744f,
    },
    {   /* [395] */
        /* x, y, z */ 2404.1772f, 0.0f, 847.28467f,
    },
    {   /* [396] */
        /* x, y, z */ 2438.253f, 0.0f, 846.2272f,
    },
    {   /* [397] */
        /* x, y, z */ 2438.622f, 0.0f, 840.14636f,
    },
    {   /* [398] */
        /* x, y, z */ 2309.591f, 0.0f, 1660.4875f,
    },
    {   /* [399] */
        /* x, y, z */ 2334.5476f, 0.0f, 1660.4875f,
    },
    {   /* [400] */
        /* x, y, z */ 2337.0654f, 0.0f, 1655.8223f,
    },
    {   /* [401] */
        /* x, y, z */ 2306.9658f, 0.0f, 1674.0048f,
    },
    {   /* [402] */
        /* x, y, z */ 2347.1233f, 0.0f, 1678.4995f,
    },
    {   /* [403] */
        /* x, y, z */ 2340.5432f, 0.0f, 1674.0048f,
    },
    {   /* [404] */
        /* x, y, z */ 2459.5269f, 0.0f, 1751.1608f,
    },
    {   /* [405] */
        /* x, y, z */ 2426.1646f, 0.0f, 1728.7926f,
    },
    {   /* [406] */
        /* x, y, z */ 2423.0652f, 0.0f, 1764.4929f,
    },
    {   /* [407] */
        /* x, y, z */ 2428.5776f, 0.0f, 1766.6207f,
    },
    {   /* [408] */
        /* x, y, z */ 2443.59f, 0.0f, 1810.7383f,
    },
    {   /* [409] */
        /* x, y, z */ 2442.9106f, 0.0f, 1798.9207f,
    },
    {   /* [410] */
        /* x, y, z */ 2581.4363f, 0.0f, 2238.0059f,
    },
    {   /* [411] */
        /* x, y, z */ 2585.8618f, 0.0f, 2248.9443f,
    },
    {   /* [412] */
        /* x, y, z */ 2603.01f, 0.0f, 2238.5059f,
    },
    {   /* [413] */
        /* x, y, z */ 2589.6587f, 0.0f, 2229.034f,
    },
    {   /* [414] */
        /* x, y, z */ 2866.464f, 0.0f, 2400.4922f,
    },
    {   /* [415] */
        /* x, y, z */ 2887.1313f, 0.0f, 2392.97f,
    },
    {   /* [416] */
        /* x, y, z */ 3799.4497f, 0.0f, 3640.4775f,
    },
    {   /* [417] */
        /* x, y, z */ 3791.647f, 0.0f, 3661.0476f,
    },
    {   /* [418] */
        /* x, y, z */ 3884.63f, -3.8489022f, 3982.1843f,
    },
    {   /* [419] */
        /* x, y, z */ 3849.791f, -3.8489022f, 3982.3462f,
    },
    {   /* [420] */
        /* x, y, z */ 1830.0857f, 0.0f, 900.02405f,
    },
    {   /* [421] */
        /* x, y, z */ 1818.6207f, 0.0f, 897.2313f,
    },
    {   /* [422] */
        /* x, y, z */ 1181.3962f, 0.0f, 663.9928f,
    },
    {   /* [423] */
        /* x, y, z */ 1149.5477f, 0.0f, 644.38416f,
    },
    {   /* [424] */
        /* x, y, z */ 2824.893f, 0.0f, 2563.3506f,
    },
    {   /* [425] */
        /* x, y, z */ 2788.5632f, 0.0f, 2573.4668f,
    },
    {   /* [426] */
        /* x, y, z */ 3952.2524f, -1.0848035f, 3816.6138f,
    },
    {   /* [427] */
        /* x, y, z */ 3921.5244f, -1.0848035f, 3795.3518f,
    },
    {   /* [428] */
        /* x, y, z */ 3940.1904f, -1.6137689f, 3834.0889f,
    },
    {   /* [429] */
        /* x, y, z */ 3909.2896f, -1.6137689f, 3813.268f,
    },
    {   /* [430] */
        /* x, y, z */ 3849.7007f, -6.5159607f, 4113.8335f,
    },
    {   /* [431] */
        /* x, y, z */ 3883.51f, -6.5159607f, 4099.8267f,
    },
    {   /* [432] */
        /* x, y, z */ 3925.285f, -8.485985f, 4193.6987f,
    },
    {   /* [433] */
        /* x, y, z */ 3925.285f, -8.485985f, 4193.6987f,
    },
    {   /* [434] */
        /* x, y, z */ 3893.6753f, -8.485985f, 4205.6636f,
    },
    {   /* [435] */
        /* x, y, z */ 3893.6753f, -8.485985f, 4205.6636f,
    },
    {   /* [436] */
        /* x, y, z */ 3899.4138f, -1.9932017f, 3827.674f,
    },
    {   /* [437] */
        /* x, y, z */ 3931.0867f, -2.0257194f, 3847.274f,
    },
    {   /* [438] */
        /* x, y, z */ 3841.4678f, -5.24963f, 4050.655f,
    },
    {   /* [439] */
        /* x, y, z */ 3875.7827f, -5.3150406f, 4049.0378f,
    },
    {   /* [440] */
        /* x, y, z */ 3905.907f, -2.643781f, 3889.9597f,
    },
    {   /* [441] */
        /* x, y, z */ 3870.1323f, -2.643781f, 3880.709f,
    },
    {   /* [442] */
        /* x, y, z */ 3870.1323f, -2.643781f, 3880.709f,
    },
    {   /* [443] */
        /* x, y, z */ 3871.5105f, -2.643781f, 3869.823f,
    },
    {   /* [444] */
        /* x, y, z */ 3871.5105f, -2.643781f, 3869.823f,
    },
    {   /* [445] */
        /* x, y, z */ 3872.5293f, -2.643781f, 3875.2998f,
    },
    {   /* [446] */
        /* x, y, z */ 3865.9663f, -2.643781f, 3883.7212f,
    },
    {   /* [447] */
        /* x, y, z */ 3867.1033f, -2.643781f, 3890.9937f,
    },
    {   /* [448] */
        /* x, y, z */ 3840.1775f, -5.4659734f, 4063.2825f,
    },
    {   /* [449] */
        /* x, y, z */ 3841.1675f, -5.818555f, 4080.134f,
    },
    {   /* [450] */
        /* x, y, z */ 3842.0842f, -5.4659734f, 4060.9934f,
    },
    {   /* [451] */
        /* x, y, z */ 3843.0894f, -5.818555f, 4077.8425f,
    },
    {   /* [452] */
        /* x, y, z */ 3840.1838f, -5.4659734f, 4063.2625f,
    },
    {   /* [453] */
        /* x, y, z */ 3841.5122f, -7.0159626f, 4136.6475f,
    },
    {   /* [454] */
        /* x, y, z */ 3837.7764f, -7.0159626f, 4127.578f,
    },
    {   /* [455] */
        /* x, y, z */ 3892.536f, -6.822875f, 4114.942f,
    },
    {   /* [456] */
        /* x, y, z */ 3892.536f, -6.822875f, 4114.942f,
    },
    {   /* [457] */
        /* x, y, z */ 3896.6301f, -7.0041986f, 4124.138f,
    },
    {   /* [458] */
        /* x, y, z */ 3896.6301f, -7.0041986f, 4124.138f,
    },
    {   /* [459] */
        /* x, y, z */ 1205.049f, 0.0f, 388.54285f,
    },
    {   /* [460] */
        /* x, y, z */ 1212.3162f, 0.0f, 392.3612f,
    },
    {   /* [461] */
        /* x, y, z */ 1887.9528f, 0.0f, 617.7339f,
    },
    {   /* [462] */
        /* x, y, z */ 1899.4083f, 0.0f, 620.5641f,
    },
    {   /* [463] */
        /* x, y, z */ 3503.6243f, -1.5f, 3561.461f,
    },
    {   /* [464] */
        /* x, y, z */ 3510.4426f, -1.5f, 3558.554f,
    },
    {   /* [465] */
        /* x, y, z */ 1933.6965f, -0.25f, 818.9011f,
    },
    {   /* [466] */
        /* x, y, z */ 1938.3839f, -0.25f, 797.27673f,
    },
    {   /* [467] */
        /* x, y, z */ 2168.5986f, 0.0f, 837.4041f,
    },
    {   /* [468] */
        /* x, y, z */ 2165.586f, 0.0f, 802.92566f,
    },
    {   /* [469] */
        /* x, y, z */ 519.4741f, 0.0f, 302.875f,
    },
    {   /* [470] */
        /* x, y, z */ 548.66095f, 0.0f, 299.15286f,
    },
    {   /* [471] */
        /* x, y, z */ 543.17267f, -1.5320698f, 256.0001f,
    },
    {   /* [472] */
        /* x, y, z */ 528.0525f, -1.6123233f, 256.7998f,
    },
    {   /* [473] */
        /* x, y, z */ 533.6169f, 0.0f, 300.38315f,
    },
    {   /* [474] */
        /* x, y, z */ 533.9944f, -4.5f, 184.23187f,
    },
    {   /* [475] */
        /* x, y, z */ 504.7011f, -4.5013213f, 187.94066f,
    },
    {   /* [476] */
        /* x, y, z */ 491.05054f, -4.5009303f, 127.80779f,
    },
    {   /* [477] */
        /* x, y, z */ 495.46906f, -4.5012274f, 169.96877f,
    },
    {   /* [478] */
        /* x, y, z */ 493.49124f, -4.5008354f, 121.7724f,
    },
    {   /* [479] */
        /* x, y, z */ 522.66205f, -4.5f, 116.63371f,
    },
    {   /* [480] */
        /* x, y, z */ 532.5286f, -4.5f, 124.28641f,
    },
    {   /* [481] */
        /* x, y, z */ 536.53033f, -4.5f, 170.92839f,
    },
    {   /* [482] */
        /* x, y, z */ 518.8519f, -4.5005035f, 185.46979f,
    },
    {   /* [483] */
        /* x, y, z */ 558.2912f, -4.5f, 122.23887f,
    },
    {   /* [484] */
        /* x, y, z */ 562.51746f, -4.5f, 168.93198f,
    },
    {   /* [485] */
        /* x, y, z */ 638.4277f, -4.5f, 186.5f,
    },
    {   /* [486] */
        /* x, y, z */ 638.4167f, -4.5f, 179.47417f,
    },
    {   /* [487] */
        /* x, y, z */ 638.8297f, -2.0f, 222.6701f,
    },
    {   /* [488] */
        /* x, y, z */ 641.72687f, -4.5f, 186.5f,
    },
    {   /* [489] */
        /* x, y, z */ 642.1154f, -2.0f, 222.09685f,
    },
    {   /* [490] */
        /* x, y, z */ 642.9589f, -0.85f, 235.459f,
    },
    {   /* [491] */
        /* x, y, z */ 644.1123f, -0.25f, 246.80283f,
    },
    {   /* [492] */
        /* x, y, z */ 648.3423f, -0.1f, 256.85083f,
    },
    {   /* [493] */
        /* x, y, z */ 653.55176f, 0.0f, 265.86108f,
    },
    {   /* [494] */
        /* x, y, z */ 658.10516f, 0.0f, 285.9292f,
    },
    {   /* [495] */
        /* x, y, z */ 660.86945f, 0.0f, 274.34637f,
    },
    {   /* [496] */
        /* x, y, z */ 662.2513f, 0.0f, 289.99063f,
    },
    {   /* [497] */
        /* x, y, z */ 673.76935f, 0.0f, 268.56302f,
    },
    {   /* [498] */
        /* x, y, z */ 662.6167f, 0.0f, 291.26343f,
    },
    {   /* [499] */
        /* x, y, z */ 673.8906f, 0.0f, 268.53998f,
    },
    {   /* [500] */
        /* x, y, z */ 676.9519f, -0.0071048364f, 297.39996f,
    },
    {   /* [501] */
        /* x, y, z */ 687.3135f, -0.011273706f, 274.9956f,
    },
    {   /* [502] */
        /* x, y, z */ 668.2801f, 0.0f, 278.87692f,
    },
    {   /* [503] */
        /* x, y, z */ 663.7744f, 0.0f, 276.16147f,
    },
    {   /* [504] */
        /* x, y, z */ 682.46106f, -0.009339318f, 285.48053f,
    },
    {   /* [505] */
        /* x, y, z */ 687.12463f, -0.009698654f, 287.74252f,
    },
    {   /* [506] */
        /* x, y, z */ 691.50757f, -0.011594559f, 277.62527f,
    },
    {   /* [507] */
        /* x, y, z */ 681.733f, -0.0075327116f, 299.9803f,
    },
    {   /* [508] */
        /* x, y, z */ 748.64594f, -0.0031266266f, 297.79028f,
    },
    {   /* [509] */
        /* x, y, z */ 740.3832f, -0.002629306f, 317.28488f,
    },
    {   /* [510] */
        /* x, y, z */ 766.8451f, 0.0f, 329.32562f,
    },
    {   /* [511] */
        /* x, y, z */ 776.10425f, -0.0005507061f, 307.0784f,
    },
    {   /* [512] */
        /* x, y, z */ 744.9111f, -0.0029070643f, 306.58276f,
    },
    {   /* [513] */
        /* x, y, z */ 771.49927f, -0.00027681605f, 318.08292f,
    },
    {   /* [514] */
        /* x, y, z */ 989.90936f, 0.0f, 438.09494f,
    },
    {   /* [515] */
        /* x, y, z */ 1053.7783f, 0.0f, 491.08432f,
    },
    {   /* [516] */
        /* x, y, z */ 1060.9277f, 0.0f, 478.14636f,
    },
    {   /* [517] */
        /* x, y, z */ 1055.7311f, 0.0f, 475.15887f,
    },
    {   /* [518] */
        /* x, y, z */ 1019.7279f, 0.0f, 454.50845f,
    },
    {   /* [519] */
        /* x, y, z */ 1081.9043f, 0.0f, 489.79623f,
    },
    {   /* [520] */
        /* x, y, z */ 1099.3949f, 0.0f, 499.4772f,
    },
    {   /* [521] */
        /* x, y, z */ 1158.581f, 0.0f, 519.5678f,
    },
    {   /* [522] */
        /* x, y, z */ 1142.5714f, 0.0f, 510.81482f,
    },
    {   /* [523] */
        /* x, y, z */ 1184.7959f, 0.0f, 559.0275f,
    },
    {   /* [524] */
        /* x, y, z */ 1194.0066f, 0.0f, 538.9516f,
    },
    {   /* [525] */
        /* x, y, z */ 1235.863f, 0.0f, 552.62274f,
    },
    {   /* [526] */
        /* x, y, z */ 1202.8105f, 0.0f, 534.1569f,
    },
    {   /* [527] */
        /* x, y, z */ 1186.6938f, 0.0f, 571.56116f,
    },
    {   /* [528] */
        /* x, y, z */ 1219.272f, 0.0f, 590.08026f,
    },
    {   /* [529] */
        /* x, y, z */ 1233.7053f, 0.0f, 590.92114f,
    },
    {   /* [530] */
        /* x, y, z */ 1244.4047f, 0.0f, 567.56445f,
    },
    {   /* [531] */
        /* x, y, z */ 1189.5582f, 0.0f, 548.66473f,
    },
    {   /* [532] */
        /* x, y, z */ 1239.9061f, 0.0f, 577.39014f,
    },
    {   /* [533] */
        /* x, y, z */ 1263.7815f, 0.0f, 590.6748f,
    },
    {   /* [534] */
        /* x, y, z */ 537.4494f, -1.5740008f, 256.44308f,
    },
    {   /* [535] */
        /* x, y, z */ 532.889f, 0.0f, 295.00037f,
    },
    {   /* [536] */
        /* x, y, z */ 547.94073f, 0.0f, 293.20178f,
    },
    {   /* [537] */
        /* x, y, z */ 518.7082f, 0.0f, 296.93628f,
    },
    {   /* [538] */
        /* x, y, z */ 542.2109f, 0.0f, 293.93423f,
    },
    {   /* [539] */
        /* x, y, z */ 544.52655f, -1.5350931f, 256.47296f,
    },
    {   /* [540] */
        /* x, y, z */ 543.4221f, -1.8738719f, 248.22768f,
    },
    {   /* [541] */
        /* x, y, z */ 541.6245f, -2.0946164f, 243.5653f,
    },
    {   /* [542] */
        /* x, y, z */ 526.3329f, -2.0660467f, 242.77881f,
    },
    {   /* [543] */
        /* x, y, z */ 510.6238f, -4.500845f, 187.17207f,
    },
    {   /* [544] */
        /* x, y, z */ 641.7365f, -4.5f, 179.5188f,
    },
    {   /* [545] */
        /* x, y, z */ 632.1691f, -4.5f, 179.51971f,
    },
    {   /* [546] */
        /* x, y, z */ 632.1632f, -4.5f, 186.5f,
    },
    {   /* [547] */
        /* x, y, z */ 632.5839f, -2.0f, 223.2333f,
    },
    {   /* [548] */
        /* x, y, z */ 633.84735f, -0.85f, 237.61684f,
    },
    {   /* [549] */
        /* x, y, z */ 649.25793f, 0.0f, 269.03427f,
    },
    {   /* [550] */
        /* x, y, z */ 656.83f, 0.0f, 277.77673f,
    },
    {   /* [551] */
        /* x, y, z */ 637.5735f, -0.25f, 249.22243f,
    },
    {   /* [552] */
        /* x, y, z */ 642.9793f, -0.1f, 259.837f,
    },
    {   /* [553] */
        /* x, y, z */ 660.8334f, 0.0f, 281.26627f,
    },
    {   /* [554] */
        /* x, y, z */ 665.3748f, 0.0f, 284.26553f,
    },
    {   /* [555] */
        /* x, y, z */ 663.0719f, 0.0f, 292.73376f,
    },
    {   /* [556] */
        /* x, y, z */ 675.9881f, -0.006847553f, 298.30386f,
    },
    {   /* [557] */
        /* x, y, z */ 680.1967f, -0.008444097f, 290.2386f,
    },
    {   /* [558] */
        /* x, y, z */ 685.1408f, -0.008901715f, 292.2453f,
    },
    {   /* [559] */
        /* x, y, z */ 749.803f, -0.0022115712f, 322.33118f,
    },
    {   /* [560] */
        /* x, y, z */ 763.6722f, -0.0003047523f, 329.19f,
    },
    {   /* [561] */
        /* x, y, z */ 769.2716f, -0.00013126574f, 323.5115f,
    },
    {   /* [562] */
        /* x, y, z */ 845.21643f, 0.0f, 372.375f,
    },
    {   /* [563] */
        /* x, y, z */ 987.302f, 0.0f, 442.8698f,
    },
    {   /* [564] */
        /* x, y, z */ 1017.0119f, 0.0f, 459.41882f,
    },
    {   /* [565] */
        /* x, y, z */ 1014.4935f, 0.0f, 468.71307f,
    },
    {   /* [566] */
        /* x, y, z */ 1014.71356f, 0.0f, 472.81168f,
    },
    {   /* [567] */
        /* x, y, z */ 1041.9108f, 0.0f, 488.3395f,
    },
    {   /* [568] */
        /* x, y, z */ 1051.0137f, 0.0f, 483.6881f,
    },
    {   /* [569] */
        /* x, y, z */ 1056.29f, 0.0f, 486.53998f,
    },
    {   /* [570] */
        /* x, y, z */ 1077.2198f, 0.0f, 498.09726f,
    },
    {   /* [571] */
        /* x, y, z */ 1053.9614f, 0.0f, 478.31302f,
    },
    {   /* [572] */
        /* x, y, z */ 1059.1144f, 0.0f, 481.39676f,
    },
    {   /* [573] */
        /* x, y, z */ 1096.7633f, 0.0f, 504.24f,
    },
    {   /* [574] */
        /* x, y, z */ 1187.2446f, 0.0f, 553.71814f,
    },
    {   /* [575] */
        /* x, y, z */ 1185.4614f, 0.0f, 563.34186f,
    },
    {   /* [576] */
        /* x, y, z */ 1220.754f, 0.0f, 586.8398f,
    },
    {   /* [577] */
        /* x, y, z */ 1221.9681f, 0.0f, 584.30945f,
    },
    {   /* [578] */
        /* x, y, z */ 1228.123f, 0.0f, 570.8685f,
    },
    {   /* [579] */
        /* x, y, z */ 1236.304f, 0.0f, 553.2191f,
    },
    {   /* [580] */
        /* x, y, z */ 1226.6162f, 0.0f, 587.0025f,
    },
    {   /* [581] */
        /* x, y, z */ 1232.9617f, 0.0f, 573.6151f,
    },
    {   /* [582] */
        /* x, y, z */ 1239.5535f, 0.0f, 559.83655f,
    },
    {   /* [583] */
        /* x, y, z */ 743.00793f, -0.0027631628f, 311.03763f,
    },
    {   /* [584] */
        /* x, y, z */ 528.34753f, -4.5002456f, 184.97171f,
    },
    {   /* [585] */
        /* x, y, z */ 1410.9547f, 0.0f, 672.04346f,
    },
    {   /* [586] */
        /* x, y, z */ 1425.2983f, 0.0f, 678.9989f,
    },
    {   /* [587] */
        /* x, y, z */ 1439.4065f, 0.0f, 684.3929f,
    },
    {   /* [588] */
        /* x, y, z */ 1502.0864f, 0.0f, 711.5196f,
    },
    {   /* [589] */
        /* x, y, z */ 1480.995f, 0.0f, 683.5615f,
    },
    {   /* [590] */
        /* x, y, z */ 1498.8286f, 0.0f, 710.712f,
    },
    {   /* [591] */
        /* x, y, z */ 1498.8286f, 0.0f, 688.0315f,
    },
    {   /* [592] */
        /* x, y, z */ 1498.8286f, 0.0f, 699.1595f,
    },
    {   /* [593] */
        /* x, y, z */ 1843.4894f, 0.0f, 773.6904f,
    },
    {   /* [594] */
        /* x, y, z */ 1936.127f, -0.25f, 807.968f,
    },
    {   /* [595] */
        /* x, y, z */ 1262.187f, 0.0f, 593.5298f,
    },
    {   /* [596] */
        /* x, y, z */ 1238.6127f, 0.0f, 580.293f,
    },
    {   /* [597] */
        /* x, y, z */ 1231.6561f, 0.0f, 576.5247f,
    },
    {   /* [598] */
        /* x, y, z */ 1259.1427f, 0.0f, 599.0119f,
    },
    {   /* [599] */
        /* x, y, z */ 1235.925f, 0.0f, 586.1032f,
    },
    {   /* [600] */
        /* x, y, z */ 1228.8906f, 0.0f, 582.2412f,
    },
    {   /* [601] */
        /* x, y, z */ 1408.7811f, 0.0f, 677.0222f,
    },
    {   /* [602] */
        /* x, y, z */ 1423.4912f, 0.0f, 684.05676f,
    },
    {   /* [603] */
        /* x, y, z */ 1438.1362f, 0.0f, 689.68555f,
    },
    {   /* [604] */
        /* x, y, z */ 1934.9792f, -0.25f, 813.1422f,
    },
    {   /* [605] */
        /* x, y, z */ 1500.6549f, 0.0f, 713.15594f,
    },
    {   /* [606] */
        /* x, y, z */ 2167.155f, 0.0f, 820.8608f,
    },
    {   /* [607] */
        /* x, y, z */ 2167.6555f, 0.0f, 826.59686f,
    },
    {   /* [608] */
        /* x, y, z */ 2168.0938f, 0.0f, 831.64984f,
    },
    {   /* [609] */
        /* x, y, z */ 2186.268f, 0.0f, 800.6251f,
    },
    {   /* [610] */
        /* x, y, z */ 2366.378f, 0.0f, 798.6535f,
    },
    {   /* [611] */
        /* x, y, z */ 2366.9941f, 0.0f, 804.34607f,
    },
    {   /* [612] */
        /* x, y, z */ 2367.588f, 0.0f, 809.42126f,
    },
    {   /* [613] */
        /* x, y, z */ 2407.7402f, 0.0f, 794.0096f,
    },
    {   /* [614] */
        /* x, y, z */ 2409.8735f, 0.0f, 823.15704f,
    },
    {   /* [615] */
        /* x, y, z */ 2435.4856f, 0.0f, 822.91876f,
    },
    {   /* [616] */
        /* x, y, z */ 2407.7712f, 0.0f, 857.43414f,
    },
    {   /* [617] */
        /* x, y, z */ 2412.3743f, 0.0f, 1025.141f,
    },
    {   /* [618] */
        /* x, y, z */ 2424.6348f, 0.0f, 823.04987f,
    },
    {   /* [619] */
        /* x, y, z */ 2424.7783f, 0.0f, 817.027f,
    },
    {   /* [620] */
        /* x, y, z */ 2407.4277f, 0.0f, 1024.9559f,
    },
    {   /* [621] */
        /* x, y, z */ 2419.6558f, 0.0f, 823.08124f,
    },
    {   /* [622] */
        /* x, y, z */ 2419.9739f, 0.0f, 817.12616f,
    },
    {   /* [623] */
        /* x, y, z */ 2416.54f, 0.0f, 823.1306f,
    },
    {   /* [624] */
        /* x, y, z */ 2402.8303f, 0.0f, 1024.7722f,
    },
    {   /* [625] */
        /* x, y, z */ 2416.9912f, 0.0f, 817.2087f,
    },
    {   /* [626] */
        /* x, y, z */ 2406.233f, 0.0f, 1044.9204f,
    },
    {   /* [627] */
        /* x, y, z */ 2411.7197f, 0.0f, 1045.1431f,
    },
    {   /* [628] */
        /* x, y, z */ 2398.9355f, 0.0f, 1177.249f,
    },
    {   /* [629] */
        /* x, y, z */ 2384.412f, 0.0f, 1225.2289f,
    },
    {   /* [630] */
        /* x, y, z */ 2371.6826f, 0.0f, 1232.9506f,
    },
    {   /* [631] */
        /* x, y, z */ 2364.4548f, 0.0f, 1403.2789f,
    },
    {   /* [632] */
        /* x, y, z */ 2393.4978f, 0.0f, 1176.6285f,
    },
    {   /* [633] */
        /* x, y, z */ 2379.0627f, 0.0f, 1224.1085f,
    },
    {   /* [634] */
        /* x, y, z */ 2369.827f, 0.0f, 1234.4609f,
    },
    {   /* [635] */
        /* x, y, z */ 2406.4895f, 0.0f, 856.1183f,
    },
    {   /* [636] */
        /* x, y, z */ 2418.2341f, 0.0f, 810.65845f,
    },
    {   /* [637] */
        /* x, y, z */ 2419.5662f, 0.0f, 792.917f,
    },
    {   /* [638] */
        /* x, y, z */ 1979.8065f, -0.25f, 824.3514f,
    },
    {   /* [639] */
        /* x, y, z */ 1978.5902f, -0.25f, 830.0426f,
    },
    {   /* [640] */
        /* x, y, z */ 1980.9951f, -0.25f, 819.0609f,
    },
    {   /* [641] */
        /* x, y, z */ 1983.406f, -0.25f, 808.2959f,
    },
    {   /* [642] */
        /* x, y, z */ 2350.4814f, 0.0f, 1601.0842f,
    },
    {   /* [643] */
        /* x, y, z */ 2598.8855f, 0.0f, 2205.88f,
    },
    {   /* [644] */
        /* x, y, z */ 2594.7104f, 0.0f, 2208.7432f,
    },
    {   /* [645] */
        /* x, y, z */ 2590.5085f, 0.0f, 2211.6235f,
    },
    {   /* [646] */
        /* x, y, z */ 2472.7576f, 0.0f, 1946.8058f,
    },
    {   /* [647] */
        /* x, y, z */ 2477.299f, 0.0f, 1944.6174f,
    },
    {   /* [648] */
        /* x, y, z */ 2481.8137f, 0.0f, 1942.4392f,
    },
    {   /* [649] */
        /* x, y, z */ 2618.4473f, 0.0f, 2232.072f,
    },
    {   /* [650] */
        /* x, y, z */ 2626.5725f, 0.0f, 2239.367f,
    },
    {   /* [651] */
        /* x, y, z */ 2639.9324f, 0.0f, 2249.9312f,
    },
    {   /* [652] */
        /* x, y, z */ 2654.4583f, 0.0f, 2258.929f,
    },
    {   /* [653] */
        /* x, y, z */ 2672.3545f, 0.0f, 2268.0425f,
    },
    {   /* [654] */
        /* x, y, z */ 2682.1328f, 0.0f, 2274.5073f,
    },
    {   /* [655] */
        /* x, y, z */ 2690.7722f, 0.0f, 2282.8865f,
    },
    {   /* [656] */
        /* x, y, z */ 2698.077f, 0.0f, 2293.9277f,
    },
    {   /* [657] */
        /* x, y, z */ 2704.2246f, 0.0f, 2305.6665f,
    },
    {   /* [658] */
        /* x, y, z */ 2718.4087f, 0.0f, 2340.7468f,
    },
    {   /* [659] */
        /* x, y, z */ 2725.9426f, 0.0f, 2359.3901f,
    },
    {   /* [660] */
        /* x, y, z */ 2757.295f, 0.0f, 2379.152f,
    },
    {   /* [661] */
        /* x, y, z */ 2739.7239f, 0.0f, 2386.4512f,
    },
    {   /* [662] */
        /* x, y, z */ 2722.4038f, 0.0f, 2393.2402f,
    },
    {   /* [663] */
        /* x, y, z */ 2718.2336f, 0.0f, 2410.571f,
    },
    {   /* [664] */
        /* x, y, z */ 2727.8667f, 0.0f, 2447.3523f,
    },
    {   /* [665] */
        /* x, y, z */ 2743.9316f, 0.0f, 2454.638f,
    },
    {   /* [666] */
        /* x, y, z */ 2732.48f, 0.0f, 2389.1274f,
    },
    {   /* [667] */
        /* x, y, z */ 2727.7617f, 0.0f, 2391.0625f,
    },
    {   /* [668] */
        /* x, y, z */ 2721.2515f, 0.0f, 2361.3545f,
    },
    {   /* [669] */
        /* x, y, z */ 2716.5195f, 0.0f, 2363.255f,
    },
    {   /* [670] */
        /* x, y, z */ 2713.7756f, 0.0f, 2342.8257f,
    },
    {   /* [671] */
        /* x, y, z */ 2709.0586f, 0.0f, 2344.7317f,
    },
    {   /* [672] */
        /* x, y, z */ 2699.5728f, 0.0f, 2307.6377f,
    },
    {   /* [673] */
        /* x, y, z */ 2694.8877f, 0.0f, 2309.6274f,
    },
    {   /* [674] */
        /* x, y, z */ 2694.0007f, 0.0f, 2296.7236f,
    },
    {   /* [675] */
        /* x, y, z */ 2689.892f, 0.0f, 2299.5398f,
    },
    {   /* [676] */
        /* x, y, z */ 2687.3267f, 0.0f, 2286.5818f,
    },
    {   /* [677] */
        /* x, y, z */ 2683.836f, 0.0f, 2290.32f,
    },
    {   /* [678] */
        /* x, y, z */ 2679.3467f, 0.0f, 2278.6423f,
    },
    {   /* [679] */
        /* x, y, z */ 2676.5203f, 0.0f, 2282.823f,
    },
    {   /* [680] */
        /* x, y, z */ 2670.2322f, 0.0f, 2272.6438f,
    },
    {   /* [681] */
        /* x, y, z */ 2668.064f, 0.0f, 2277.274f,
    },
    {   /* [682] */
        /* x, y, z */ 2652.3374f, 0.0f, 2263.5327f,
    },
    {   /* [683] */
        /* x, y, z */ 2650.206f, 0.0f, 2268.1719f,
    },
    {   /* [684] */
        /* x, y, z */ 2637.5f, 0.0f, 2254.3247f,
    },
    {   /* [685] */
        /* x, y, z */ 2635.0178f, 0.0f, 2258.8003f,
    },
    {   /* [686] */
        /* x, y, z */ 2623.9148f, 0.0f, 2243.701f,
    },
    {   /* [687] */
        /* x, y, z */ 2621.2407f, 0.0f, 2248.0508f,
    },
    {   /* [688] */
        /* x, y, z */ 2615.2957f, 0.0f, 2235.9966f,
    },
    {   /* [689] */
        /* x, y, z */ 2612.137f, 0.0f, 2239.929f,
    },
    {   /* [690] */
        /* x, y, z */ 2589.457f, 0.0f, 2226.0923f,
    },
    {   /* [691] */
        /* x, y, z */ 2599.8086f, 0.0f, 2238.8594f,
    },
    {   /* [692] */
        /* x, y, z */ 2422.2317f, 0.0f, 862.4493f,
    },
    {   /* [693] */
        /* x, y, z */ 1226.8982f, 0.0f, 573.3529f,
    },
    {   /* [694] */
        /* x, y, z */ 2761.523f, 0.0f, 2447.5466f,
    },
    {   /* [695] */
        /* x, y, z */ 2748.8188f, 0.0f, 2452.682f,
    },
    {   /* [696] */
        /* x, y, z */ 2753.145f, 0.0f, 2450.9272f,
    },
    {   /* [697] */
        /* x, y, z */ 2759.007f, 0.0f, 2448.6394f,
    },
    {   /* [698] */
        /* x, y, z */ 2864.7751f, 0.0f, 2517.9836f,
    },
    {   /* [699] */
        /* x, y, z */ 2915.9182f, 0.0f, 2481.5166f,
    },
    {   /* [700] */
        /* x, y, z */ 2887.518f, 0.0f, 2510.1938f,
    },
    {   /* [701] */
        /* x, y, z */ 2962.912f, 0.0f, 2660.9573f,
    },
    {   /* [702] */
        /* x, y, z */ 2965.9075f, 0.0f, 2672.8975f,
    },
    {   /* [703] */
        /* x, y, z */ 2968.602f, 0.0f, 2686.1558f,
    },
    {   /* [704] */
        /* x, y, z */ 2963.2776f, 0.0f, 2687.0007f,
    },
    {   /* [705] */
        /* x, y, z */ 2960.7305f, 0.0f, 2674.1794f,
    },
    {   /* [706] */
        /* x, y, z */ 2957.6619f, 0.0f, 2662.4072f,
    },
    {   /* [707] */
        /* x, y, z */ 2889.336f, 0.0f, 2515.349f,
    },
    {   /* [708] */
        /* x, y, z */ 2818.0405f, 0.0f, 2539.9001f,
    },
    {   /* [709] */
        /* x, y, z */ 3377.7734f, 0.0f, 3378.341f,
    },
    {   /* [710] */
        /* x, y, z */ 3406.9438f, 0.0f, 3408.1567f,
    },
    {   /* [711] */
        /* x, y, z */ 3474.6846f, 0.0f, 3476.8909f,
    },
    {   /* [712] */
        /* x, y, z */ 3453.218f, 0.0f, 3494.5347f,
    },
    {   /* [713] */
        /* x, y, z */ 3478.1306f, 0.0f, 3528.1375f,
    },
    {   /* [714] */
        /* x, y, z */ 3542.4197f, 0.0f, 3535.3853f,
    },
    {   /* [715] */
        /* x, y, z */ 3559.5166f, 0.0f, 3545.7002f,
    },
    {   /* [716] */
        /* x, y, z */ 3635.593f, 0.0f, 3591.3738f,
    },
    {   /* [717] */
        /* x, y, z */ 3648.3064f, 0.0f, 3597.9812f,
    },
    {   /* [718] */
        /* x, y, z */ 3661.2932f, 0.0f, 3603.4978f,
    },
    {   /* [719] */
        /* x, y, z */ 3719.034f, 0.0f, 3623.9268f,
    },
    {   /* [720] */
        /* x, y, z */ 3736.7175f, 0.0f, 3630.1936f,
    },
    {   /* [721] */
        /* x, y, z */ 3795.4404f, 0.0f, 3650.9856f,
    },
    {   /* [722] */
        /* x, y, z */ 4008.8533f, 0.0f, 3706.861f,
    },
    {   /* [723] */
        /* x, y, z */ 3972.0234f, 0.0f, 3699.0715f,
    },
    {   /* [724] */
        /* x, y, z */ 3981.9192f, 0.0f, 3738.0515f,
    },
    {   /* [725] */
        /* x, y, z */ 3961.5396f, 0.0f, 3769.5332f,
    },
    {   /* [726] */
        /* x, y, z */ 3948.0388f, -0.5f, 3784.4988f,
    },
    {   /* [727] */
        /* x, y, z */ 3934.496f, -1.0848035f, 3804.3088f,
    },
    {   /* [728] */
        /* x, y, z */ 3922.3672f, -1.6137689f, 3822.0588f,
    },
    {   /* [729] */
        /* x, y, z */ 3912.8345f, -2.01211f, 3835.9514f,
    },
    {   /* [730] */
        /* x, y, z */ 3904.5447f, -2.3792982f, 3849.5764f,
    },
    {   /* [731] */
        /* x, y, z */ 3894.9092f, -2.643781f, 3866.194f,
    },
    {   /* [732] */
        /* x, y, z */ 3886.1965f, -2.643781f, 3884.8525f,
    },
    {   /* [733] */
        /* x, y, z */ 3879.8875f, -2.643781f, 3906.0723f,
    },
    {   /* [734] */
        /* x, y, z */ 3860.6807f, -3.8489022f, 3982.3105f,
    },
    {   /* [735] */
        /* x, y, z */ 3856.118f, -4.530951f, 4015.5134f,
    },
    {   /* [736] */
        /* x, y, z */ 3852.1755f, -5.288193f, 4050.116f,
    },
    {   /* [737] */
        /* x, y, z */ 3854.5332f, -6.0309496f, 4085.3005f,
    },
    {   /* [738] */
        /* x, y, z */ 2933.7515f, 0.0f, 2613.5645f,
    },
    {   /* [739] */
        /* x, y, z */ 2937.6406f, 0.0f, 2625.4536f,
    },
    {   /* [740] */
        /* x, y, z */ 3374.4968f, 0.0f, 3382.603f,
    },
    {   /* [741] */
        /* x, y, z */ 3861.6035f, -6.5159607f, 4108.858f,
    },
    {   /* [742] */
        /* x, y, z */ 3903.4421f, -8.485985f, 4201.973f,
    },
    {   /* [743] */
        /* x, y, z */ 3913.1855f, -8.485985f, 4224.6445f,
    },
    {   /* [744] */
        /* x, y, z */ 3919.0278f, -8.485985f, 4239.5234f,
    },
    {   /* [745] */
        /* x, y, z */ 3922.066f, -8.485985f, 4254.185f,
    },
    {   /* [746] */
        /* x, y, z */ 3923.2673f, -8.485985f, 4263.114f,
    },
    {   /* [747] */
        /* x, y, z */ 3913.2812f, -8.485985f, 4298.146f,
    },
    {   /* [748] */
        /* x, y, z */ 3924.0156f, -8.485985f, 4300.905f,
    },
    {   /* [749] */
        /* x, y, z */ 3917.5083f, -8.485985f, 4261.6367f,
    },
    {   /* [750] */
        /* x, y, z */ 3916.8018f, -8.485985f, 4255.1523f,
    },
    {   /* [751] */
        /* x, y, z */ 3913.6672f, -8.485985f, 4240.641f,
    },
    {   /* [752] */
        /* x, y, z */ 3907.9749f, -8.485985f, 4225.7637f,
    },
    {   /* [753] */
        /* x, y, z */ 3898.4924f, -8.485985f, 4203.8364f,
    },
    {   /* [754] */
        /* x, y, z */ 3854.8699f, -6.5159607f, 4111.7017f,
    },
    {   /* [755] */
        /* x, y, z */ 3849.0476f, -6.0309496f, 4086.714f,
    },
    {   /* [756] */
        /* x, y, z */ 3846.74f, -5.268696f, 4050.4163f,
    },
    {   /* [757] */
        /* x, y, z */ 3850.754f, -4.530951f, 4015.6382f,
    },
    {   /* [758] */
        /* x, y, z */ 3855.1558f, -3.8489022f, 3982.3271f,
    },
    {   /* [759] */
        /* x, y, z */ 3868.7437f, -2.643781f, 3905.2625f,
    },
    {   /* [760] */
        /* x, y, z */ 3855.061f, -6.8291235f, 4130.5923f,
    },
    {   /* [761] */
        /* x, y, z */ 3851.1094f, -6.702608f, 4122.0815f,
    },
    {   /* [762] */
        /* x, y, z */ 3852.8174f, -6.7968817f, 4131.531f,
    },
    {   /* [763] */
        /* x, y, z */ 3849.0093f, -6.7366176f, 4122.9814f,
    },
    {   /* [764] */
        /* x, y, z */ 3839.2996f, -5.7907877f, 4082.4155f,
    },
    {   /* [765] */
        /* x, y, z */ 3838.4082f, -5.508881f, 4065.361f,
    },
    {   /* [766] */
        /* x, y, z */ 3875.5928f, -2.643781f, 3882.1536f,
    },
    {   /* [767] */
        /* x, y, z */ 3873.867f, -2.643781f, 3905.6306f,
    },
    {   /* [768] */
        /* x, y, z */ 3880.43f, -2.643781f, 3883.4229f,
    },
    {   /* [769] */
        /* x, y, z */ 3884.5571f, -2.643781f, 3862.2139f,
    },
    {   /* [770] */
        /* x, y, z */ 3889.3735f, -2.643781f, 3864.093f,
    },
    {   /* [771] */
        /* x, y, z */ 3894.5781f, -2.3792982f, 3844.8262f,
    },
    {   /* [772] */
        /* x, y, z */ 3899.2468f, -2.3792982f, 3847.043f,
    },
    {   /* [773] */
        /* x, y, z */ 3904.2659f, -2.000177f, 3830.6782f,
    },
    {   /* [774] */
        /* x, y, z */ 3908.5378f, -2.0043888f, 3833.3113f,
    },
    {   /* [775] */
        /* x, y, z */ 3914.014f, -1.6137689f, 3816.4438f,
    },
    {   /* [776] */
        /* x, y, z */ 3918.2107f, -1.6137689f, 3819.2488f,
    },
    {   /* [777] */
        /* x, y, z */ 3926.2617f, -1.0848035f, 3798.6042f,
    },
    {   /* [778] */
        /* x, y, z */ 3930.3752f, -1.0848035f, 3801.4482f,
    },
    {   /* [779] */
        /* x, y, z */ 3939.503f, -0.5f, 3779.0447f,
    },
    {   /* [780] */
        /* x, y, z */ 3943.8103f, -0.5f, 3781.7642f,
    },
    {   /* [781] */
        /* x, y, z */ 3950.059f, 0.0f, 3761.9463f,
    },
    {   /* [782] */
        /* x, y, z */ 3953.8643f, 0.0f, 3764.4473f,
    },
    {   /* [783] */
        /* x, y, z */ 3957.6917f, 0.0f, 3766.9834f,
    },
    {   /* [784] */
        /* x, y, z */ 3970.3823f, 0.0f, 3733.6582f,
    },
    {   /* [785] */
        /* x, y, z */ 3973.1045f, 0.0f, 3734.7136f,
    },
    {   /* [786] */
        /* x, y, z */ 3977.5671f, 0.0f, 3736.394f,
    },
    {   /* [787] */
        /* x, y, z */ 3793.6814f, 0.0f, 3655.745f,
    },
    {   /* [788] */
        /* x, y, z */ 3902.4138f, 0.0f, 3705.8035f,
    },
    {   /* [789] */
        /* x, y, z */ 3914.203f, 0.0f, 3710.1167f,
    },
    {   /* [790] */
        /* x, y, z */ 3735.8374f, 0.0f, 3635.205f,
    },
    {   /* [791] */
        /* x, y, z */ 3718.7317f, 0.0f, 3637.318f,
    },
    {   /* [792] */
        /* x, y, z */ 3718.165f, 0.0f, 3628.9924f,
    },
    {   /* [793] */
        /* x, y, z */ 3659.602f, 0.0f, 3608.2756f,
    },
    {   /* [794] */
        /* x, y, z */ 3646.1836f, 0.0f, 3602.483f,
    },
    {   /* [795] */
        /* x, y, z */ 3633.1082f, 0.0f, 3595.6775f,
    },
    {   /* [796] */
        /* x, y, z */ 3557.0005f, 0.0f, 3550.0264f,
    },
    {   /* [797] */
        /* x, y, z */ 3537.016f, 0.0f, 3544.5288f,
    },
    {   /* [798] */
        /* x, y, z */ 3540.0637f, 0.0f, 3539.2703f,
    },
    {   /* [799] */
        /* x, y, z */ 3731.8108f, 0.0f, 3639.9006f,
    },
    {   /* [800] */
        /* x, y, z */ 3733.6172f, 0.0f, 3629.0837f,
    },
    {   /* [801] */
        /* x, y, z */ 3492.6824f, 0.0f, 3532.846f,
    },
    {   /* [802] */
        /* x, y, z */ 2914.6343f, 0.0f, 2512.544f,
    },
    {   /* [803] */
        /* x, y, z */ 2911.269f, 0.0f, 2513.6667f,
    },
    {   /* [804] */
        /* x, y, z */ 2322.348f, 0.0f, 1610.707f,
    },
    {   /* [805] */
        /* x, y, z */ 2349.0852f, 0.0f, 1597.9249f,
    },
    {   /* [806] */
        /* x, y, z */ 2317.8518f, 0.0f, 1612.8564f,
    },
    {   /* [807] */
        /* x, y, z */ 1867.9574f, 0.0f, 796.4725f,
    },
    {   /* [808] */
        /* x, y, z */ 1866.6752f, 0.0f, 802.1154f,
    },
    {   /* [809] */
        /* x, y, z */ 1869.1752f, 0.0f, 791.2262f,
    },
    {   /* [810] */
        /* x, y, z */ 1662.4774f, 0.0f, 739.82996f,
    },
    {   /* [811] */
        /* x, y, z */ 1661.1622f, 0.0f, 745.09827f,
    },
    {   /* [812] */
        /* x, y, z */ 1659.7814f, 0.0f, 750.70013f,
    },
    {   /* [813] */
        /* x, y, z */ 1665.1077f, 0.0f, 729.38556f,
    },
    {   /* [814] */
        /* x, y, z */ 1508.7728f, 0.0f, 707.1947f,
    },
    {   /* [815] */
        /* x, y, z */ 1507.9304f, 0.0f, 712.9538f,
    },
    {   /* [816] */
        /* x, y, z */ 1509.5254f, 0.0f, 701.8124f,
    },
    {   /* [817] */
        /* x, y, z */ 1511.0312f, 0.0f, 691.0668f,
    },
    {   /* [818] */
        /* x, y, z */ 1301.8901f, 0.0f, 617.9968f,
    },
    {   /* [819] */
        /* x, y, z */ 1304.4454f, 0.0f, 613.1803f,
    },
    {   /* [820] */
        /* x, y, z */ 1299.2383f, 0.0f, 623.0672f,
    },
    {   /* [821] */
        /* x, y, z */ 1309.4982f, 0.0f, 603.61896f,
    },
    {   /* [822] */
        /* x, y, z */ 1060.7924f, 0.0f, 453.41235f,
    },
    {   /* [823] */
        /* x, y, z */ 1046.7512f, 0.0f, 474.34225f,
    },
    {   /* [824] */
        /* x, y, z */ 1040.4113f, 0.0f, 483.75696f,
    },
    {   /* [825] */
        /* x, y, z */ 1037.2507f, 0.0f, 488.39456f,
    },
    {   /* [826] */
        /* x, y, z */ 692.70856f, -0.009772427f, 289.7494f,
    },
    {   /* [827] */
        /* x, y, z */ 691.1153f, -0.009187397f, 294.43134f,
    },
    {   /* [828] */
        /* x, y, z */ 696.20544f, -0.01096423f, 279.4737f,
    },
    {   /* [829] */
        /* x, y, z */ 654.9822f, -4.5f, 171.75645f,
    },
    {   /* [830] */
        /* x, y, z */ 641.6771f, -4.5f, 171.72322f,
    },
    {   /* [831] */
        /* x, y, z */ 638.41406f, -4.5f, 171.71762f,
    },
    {   /* [832] */
        /* x, y, z */ 526.88184f, -1.9090484f, 247.05948f,
    },
    {   /* [833] */
        /* x, y, z */ 2343.6892f, 0.0f, 1644.1382f,
    },
    {   /* [834] */
        /* x, y, z */ 2339.1228f, 0.0f, 1646.3201f,
    },
    {   /* [835] */
        /* x, y, z */ 2348.2832f, 0.0f, 1641.8757f,
    },
    {   /* [836] */
        /* x, y, z */ 2333.916f, 0.0f, 1648.7865f,
    },
    {   /* [837] */
        /* x, y, z */ 2413.3264f, 0.0f, 851.1463f,
    },
    {   /* [838] */
        /* x, y, z */ 2408.159f, 0.0f, 850.94116f,
    },
    {   /* [839] */
        /* x, y, z */ 2422.83f, 0.0f, 851.5236f,
    },
    {   /* [840] */
        /* x, y, z */ 2433.7007f, 0.0f, 851.9552f,
    },
    {   /* [841] */
        /* x, y, z */ 1896.1624f, -0.02973223f, 803.51715f,
    },
    {   /* [842] */
        /* x, y, z */ 1897.2921f, -0.029186584f, 798.2061f,
    },
    {   /* [843] */
        /* x, y, z */ 1894.9647f, -0.030307638f, 809.1474f,
    },
    {   /* [844] */
        /* x, y, z */ 1899.5433f, -0.028053604f, 787.62317f,
    },
    {   /* [845] */
        /* x, y, z */ 1694.7522f, 0.0f, 747.87695f,
    },
    {   /* [846] */
        /* x, y, z */ 1693.7313f, 0.0f, 753.2123f,
    },
    {   /* [847] */
        /* x, y, z */ 1692.6501f, 0.0f, 758.8631f,
    },
    {   /* [848] */
        /* x, y, z */ 1696.7861f, 0.0f, 737.2467f,
    },
    {   /* [849] */
        /* x, y, z */ 1536.1653f, 0.0f, 714.0459f,
    },
    {   /* [850] */
        /* x, y, z */ 1536.1829f, 0.0f, 719.9475f,
    },
    {   /* [851] */
        /* x, y, z */ 1536.1486f, 0.0f, 708.43494f,
    },
    {   /* [852] */
        /* x, y, z */ 1536.1154f, 0.0f, 697.31866f,
    },
    {   /* [853] */
        /* x, y, z */ 1325.0055f, 0.0f, 630.7492f,
    },
    {   /* [854] */
        /* x, y, z */ 1327.1604f, 0.0f, 625.7494f,
    },
    {   /* [855] */
        /* x, y, z */ 1322.7186f, 0.0f, 636.0553f,
    },
    {   /* [856] */
        /* x, y, z */ 1331.4553f, 0.0f, 615.78394f,
    },
    {   /* [857] */
        /* x, y, z */ 632.5071f, -2.5295403f, 215.57518f,
    },
    {   /* [858] */
        /* x, y, z */ 638.75073f, -2.4911945f, 215.56348f,
    },
    {   /* [859] */
        /* x, y, z */ 627.2265f, -2.5589437f, 215.5886f,
    },
    {   /* [860] */
        /* x, y, z */ 652.77637f, -2.385518f, 215.52374f,
    },
    {   /* [861] */
        /* x, y, z */ 642.01575f, -2.4597175f, 215.55106f,
    },
    {   /* [862] */
        /* x, y, z */ 620.4714f, -4.5f, 117.01603f,
    },
    {   /* [863] */
        /* x, y, z */ 620.82904f, -4.5f, 143.54333f,
    },
    {   /* [864] */
        /* x, y, z */ 560.19867f, -4.5f, 143.06772f,
    },
    {   /* [865] */
        /* x, y, z */ 641.61847f, -4.5f, 115.34015f,
    },
    {   /* [866] */
        /* x, y, z */ 641.78406f, -4.5f, 143.55043f,
    },
    {   /* [867] */
        /* x, y, z */ 620.91223f, -4.5f, 152.1562f,
    },
    {   /* [868] */
        /* x, y, z */ 534.22644f, -4.5f, 144.22122f,
    },
    {   /* [869] */
        /* x, y, z */ 2770.4912f, 0.0f, 2491.3923f,
    },
    {   /* [870] */
        /* x, y, z */ 2765.7258f, 0.0f, 2493.3308f,
    },
    {   /* [871] */
        /* x, y, z */ 2775.1584f, 0.0f, 2489.503f,
    },
    {   /* [872] */
        /* x, y, z */ 2760.375f, 0.0f, 2495.4692f,
    },
    {   /* [873] */
        /* x, y, z */ 2770.5452f, 0.0f, 2469.7695f,
    },
    {   /* [874] */
        /* x, y, z */ 2762.0742f, 0.0f, 2473.1702f,
    },
    {   /* [875] */
        /* x, y, z */ 2757.7847f, 0.0f, 2474.9397f,
    },
    {   /* [876] */
        /* x, y, z */ 2752.896f, 0.0f, 2476.9355f,
    },
    {   /* [877] */
        /* x, y, z */ 2767.9875f, 0.0f, 2470.8604f,
    },
    {   /* [878] */
        /* x, y, z */ 2506.1055f, 0.0f, 2035.8534f,
    },
    {   /* [879] */
        /* x, y, z */ 2511.382f, 0.0f, 2033.5267f,
    },
    {   /* [880] */
        /* x, y, z */ 2515.9812f, 0.0f, 2031.447f,
    },
    {   /* [881] */
        /* x, y, z */ 2520.5215f, 0.0f, 2029.4293f,
    },
    {   /* [882] */
        /* x, y, z */ 2537.3108f, 0.0f, 2021.927f,
    },
    {   /* [883] */
        /* x, y, z */ 2473.47f, 0.0f, 1981.3661f,
    },
    {   /* [884] */
        /* x, y, z */ 2463.4595f, 0.0f, 1957.8036f,
    },
    {   /* [885] */
        /* x, y, z */ 2435.8772f, 0.048522703f, 1969.531f,
    },
    {   /* [886] */
        /* x, y, z */ 2445.8743f, 0.050288f, 1993.0916f,
    },
    {   /* [887] */
        /* x, y, z */ 2505.596f, 0.0f, 1937.3607f,
    },
    {   /* [888] */
        /* x, y, z */ 2515.8357f, 0.0f, 1960.9312f,
    },
    {   /* [889] */
        /* x, y, z */ 2547.0771f, 0.0035743378f, 1942.9373f,
    },
    {   /* [890] */
        /* x, y, z */ 2534.2688f, 0.0f, 1920.793f,
    },
    {   /* [891] */
        /* x, y, z */ 2513.9976f, 0.0f, 1969.2583f,
    },
    {   /* [892] */
        /* x, y, z */ 2480.045f, 0.0f, 1984.8488f,
    },
    {   /* [893] */
        /* x, y, z */ 2495.1304f, 0.0f, 2018.8788f,
    },
    {   /* [894] */
        /* x, y, z */ 2529.2314f, 0.0f, 2003.6742f,
    },
    {   /* [895] */
        /* x, y, z */ 2516.4f, 0.0f, 1974.6853f,
    },
    {   /* [896] */
        /* x, y, z */ 2482.4644f, 0.0f, 1990.2909f,
    },
    {   /* [897] */
        /* x, y, z */ 2499.6455f, 0.0f, 1982.3839f,
    },
    {   /* [898] */
        /* x, y, z */ 2512.4268f, 0.0f, 2011.1589f,
    },
    {   /* [899] */
        /* x, y, z */ 2497.9238f, 0.0f, 1976.7002f,
    },
    {   /* [900] */
        /* x, y, z */ 2504.2832f, 0.0f, 1992.8248f,
    },
    {   /* [901] */
        /* x, y, z */ 2487.0273f, 0.0f, 2000.5209f,
    },
    {   /* [902] */
        /* x, y, z */ 2521.1362f, 0.0f, 1985.3854f,
    },
    {   /* [903] */
        /* x, y, z */ 2501.6409f, 0.0f, 1994.0198f,
    },
    {   /* [904] */
        /* x, y, z */ 2508.3003f, 0.0f, 2012.9797f,
    },
    {   /* [905] */
        /* x, y, z */ 2495.9875f, 0.0f, 1996.5553f,
    },
    {   /* [906] */
        /* x, y, z */ 2504.064f, 0.0f, 2014.9011f,
    },
    {   /* [907] */
        /* x, y, z */ 2490.4067f, 0.0f, 1999.0507f,
    },
    {   /* [908] */
        /* x, y, z */ 2498.5408f, 0.0f, 2017.4086f,
    },
    {   /* [909] */
        /* x, y, z */ 2035.6799f, -0.25f, 860.1958f,
    },
    {   /* [910] */
        /* x, y, z */ 2002.1855f, -0.25f, 862.0063f,
    },
    {   /* [911] */
        /* x, y, z */ 2010.2869f, -0.25f, 808.4938f,
    },
    {   /* [912] */
        /* x, y, z */ 2035.153f, -0.25f, 831.4688f,
    },
    {   /* [913] */
        /* x, y, z */ 2041.3264f, -0.25f, 812.1732f,
    },
    {   /* [914] */
        /* x, y, z */ 2080.865f, -0.18271527f, 850.349f,
    },
    {   /* [915] */
        /* x, y, z */ 2078.6277f, -0.25f, 830.8031f,
    },
    {   /* [916] */
        /* x, y, z */ 2100.3853f, -0.13990349f, 845.03906f,
    },
    {   /* [917] */
        /* x, y, z */ 2098.4956f, -0.16895984f, 828.5286f,
    },
    {   /* [918] */
        /* x, y, z */ 2099.1272f, -0.15784322f, 834.25214f,
    },
    {   /* [919] */
        /* x, y, z */ 2099.7034f, -0.15108946f, 839.3218f,
    },
    {   /* [920] */
        /* x, y, z */ 2079.23f, -0.23188588f, 836.01953f,
    },
    {   /* [921] */
        /* x, y, z */ 2079.7556f, -0.21607505f, 840.58154f,
    },
    {   /* [922] */
        /* x, y, z */ 2080.2856f, -0.20013548f, 845.1573f,
    },
    {   /* [923] */
        /* x, y, z */ 1862.1174f, 0.0f, 795.0418f,
    },
    {   /* [924] */
        /* x, y, z */ 1860.7983f, 0.0f, 800.6646f,
    },
    {   /* [925] */
        /* x, y, z */ 1863.3586f, 0.0f, 789.75073f,
    },
    {   /* [926] */
        /* x, y, z */ 1865.823f, 0.0f, 779.2459f,
    },
    {   /* [927] */
        /* x, y, z */ 1840.5525f, 0.0f, 784.05524f,
    },
    {   /* [928] */
        /* x, y, z */ 1839.3062f, 0.0f, 789.4132f,
    },
    {   /* [929] */
        /* x, y, z */ 1838.0079f, 0.0f, 794.99445f,
    },
    {   /* [930] */
        /* x, y, z */ 1639.2661f, 0.0f, 739.6782f,
    },
    {   /* [931] */
        /* x, y, z */ 1637.8701f, 0.0f, 745.25116f,
    },
    {   /* [932] */
        /* x, y, z */ 1640.5902f, 0.0f, 734.3926f,
    },
    {   /* [933] */
        /* x, y, z */ 1643.2168f, 0.0f, 723.9073f,
    },
    {   /* [934] */
        /* x, y, z */ 1502.8683f, 0.0f, 705.78436f,
    },
    {   /* [935] */
        /* x, y, z */ 1503.647f, 0.0f, 700.37695f,
    },
    {   /* [936] */
        /* x, y, z */ 1505.1492f, 0.0f, 689.6344f,
    },
    {   /* [937] */
        /* x, y, z */ 1478.0083f, 0.0f, 699.5804f,
    },
    {   /* [938] */
        /* x, y, z */ 1476.8452f, 0.0f, 705.2202f,
    },
    {   /* [939] */
        /* x, y, z */ 1479.0228f, 0.0f, 694.2212f,
    },
    {   /* [940] */
        /* x, y, z */ 1481.1622f, 0.0f, 683.5826f,
    },
    {   /* [941] */
        /* x, y, z */ 1296.6633f, 0.0f, 615.1004f,
    },
    {   /* [942] */
        /* x, y, z */ 1299.2063f, 0.0f, 610.298f,
    },
    {   /* [943] */
        /* x, y, z */ 1293.9767f, 0.0f, 620.1741f,
    },
    {   /* [944] */
        /* x, y, z */ 1304.2682f, 0.0f, 600.7387f,
    },
    {   /* [945] */
        /* x, y, z */ 1280.0819f, 0.0f, 599.7194f,
    },
    {   /* [946] */
        /* x, y, z */ 1277.4003f, 0.0f, 604.74603f,
    },
    {   /* [947] */
        /* x, y, z */ 1274.7129f, 0.0f, 609.7836f,
    },
    {   /* [948] */
        /* x, y, z */ 1285.1694f, 0.0f, 590.18274f,
    },
    {   /* [949] */
        /* x, y, z */ 946.2408f, 0.0f, 413.88306f,
    },
    {   /* [950] */
        /* x, y, z */ 943.8181f, 0.0f, 418.78226f,
    },
    {   /* [951] */
        /* x, y, z */ 941.2789f, 0.0f, 423.91718f,
    },
    {   /* [952] */
        /* x, y, z */ 951.04504f, 0.0f, 404.12244f,
    },
    {   /* [953] */
        /* x, y, z */ 851.43365f, 0.0f, 361.34897f,
    },
    {   /* [954] */
        /* x, y, z */ 849.28094f, 0.0f, 366.3706f,
    },
    {   /* [955] */
        /* x, y, z */ 855.7093f, 0.0f, 351.27106f,
    },
    {   /* [956] */
        /* x, y, z */ 856.81323f, 0.0f, 364.24277f,
    },
    {   /* [957] */
        /* x, y, z */ 854.63696f, 0.0f, 369.3041f,
    },
    {   /* [958] */
        /* x, y, z */ 852.3594f, 0.0f, 374.57437f,
    },
    {   /* [959] */
        /* x, y, z */ 2485.8257f, 0.0f, 1988.7456f,
    },
    {   /* [960] */
        /* x, y, z */ 2491.3816f, 0.0f, 1986.167f,
    },
    {   /* [961] */
        /* x, y, z */ 2496.9263f, 0.0f, 1983.6718f,
    },
    {   /* [962] */
        /* x, y, z */ 2754.6042f, 0.0f, 2436.577f,
    },
    {   /* [963] */
        /* x, y, z */ 561.00604f, -4.5f, 151.85973f,
    },
    {   /* [964] */
        /* x, y, z */ 561.2221f, -4.5f, 154.36217f,
    },
    {   /* [965] */
        /* x, y, z */ 614.9926f, -4.5f, 155.06221f,
    },
    {   /* [966] */
        /* x, y, z */ 560.60614f, -4.5f, 147.6388f,
    },
    {   /* [967] */
        /* x, y, z */ 620.87286f, -4.5f, 148.14912f,
    },
    {   /* [968] */
        /* x, y, z */ 561.65f, -4.5f, 159.17525f,
    },
    {   /* [969] */
        /* x, y, z */ 615.0147f, -4.5f, 159.29944f,
    },
    {   /* [970] */
        /* x, y, z */ 562.0412f, -4.5f, 163.57526f,
    },
    {   /* [971] */
        /* x, y, z */ 615.0395f, -4.5f, 164.0447f,
    },
    {   /* [972] */
        /* x, y, z */ 536.0239f, -4.5f, 165.67737f,
    },
    {   /* [973] */
        /* x, y, z */ 535.6383f, -4.5f, 161.084f,
    },
    {   /* [974] */
        /* x, y, z */ 535.15546f, -4.5f, 155.63448f,
    },
    {   /* [975] */
        /* x, y, z */ 514.3981f, -4.500437f, 162.87866f,
    },
    {   /* [976] */
        /* x, y, z */ 534.67505f, -4.5f, 149.32413f,
    },
    {   /* [977] */
        /* x, y, z */ 590.8027f, -4.5f, 147.8945f,
    },
    {   /* [978] */
        /* x, y, z */ 591.1282f, -4.5f, 152.0088f,
    },
    {   /* [979] */
        /* x, y, z */ 591.347f, -4.5f, 154.7741f,
    },
    {   /* [980] */
        /* x, y, z */ 591.70483f, -4.5f, 159.29718f,
    },
    {   /* [981] */
        /* x, y, z */ 592.0669f, -4.5f, 163.87372f,
    },
    {   /* [982] */
        /* x, y, z */ 592.4837f, -4.5f, 169.14206f,
    },
    {   /* [983] */
        /* x, y, z */ 590.4396f, -4.5f, 143.30495f,
    },
    {   /* [984] */
        /* x, y, z */ 636.7176f, -4.5f, 152.15263f,
    },
    {   /* [985] */
        /* x, y, z */ 636.7137f, -4.5f, 143.54878f,
    },
    {   /* [986] */
        /* x, y, z */ 3946.872f, -8.485985f, 4391.0815f,
    },
    {   /* [987] */
        /* x, y, z */ 3946.2483f, -8.485985f, 4396.0386f,
    },
    {   /* [988] */
        /* x, y, z */ 3945.5745f, -8.485985f, 4402.149f,
    },
    {   /* [989] */
        /* x, y, z */ 3945.1985f, -8.485985f, 4405.8857f,
    },
    {   /* [990] */
        /* x, y, z */ 3947.9382f, -8.485985f, 4380.1846f,
    },
    {   /* [991] */
        /* x, y, z */ 3968.0115f, -8.485985f, 4396.353f,
    },
    {   /* [992] */
        /* x, y, z */ 3967.356f, -8.485985f, 4401.289f,
    },
    {   /* [993] */
        /* x, y, z */ 3966.6497f, -8.485985f, 4407.388f,
    },
    {   /* [994] */
        /* x, y, z */ 3966.2358f, -8.485985f, 4412.133f,
    },
    {   /* [995] */
        /* x, y, z */ 4339.659f, -8.485985f, 4494.409f,
    },
    {   /* [996] */
        /* x, y, z */ 4367.8525f, -8.485985f, 4497.2427f,
    },
    {   /* [997] */
        /* x, y, z */ 4726.4106f, -8.485985f, 4490.962f,
    },
    {   /* [998] */
        /* x, y, z */ 3905.2156f, -8.485985f, 4323.521f,
    },
    {   /* [999] */
        /* x, y, z */ 3924.9612f, -8.485985f, 4328.493f,
    },
    {   /* [1000] */
        /* x, y, z */ 3910.42f, -8.485985f, 4324.7065f,
    },
    {   /* [1001] */
        /* x, y, z */ 3914.945f, -8.485985f, 4325.8755f,
    },
    {   /* [1002] */
        /* x, y, z */ 3917.7976f, -8.485985f, 4299.3174f,
    },
    {   /* [1003] */
        /* x, y, z */ 3921.2412f, -8.485985f, 4327.5615f,
    },
    {   /* [1004] */
        /* x, y, z */ 3904.255f, -8.485985f, 4333.3794f,
    },
    {   /* [1005] */
        /* x, y, z */ 3924.1619f, -8.485985f, 4335.6035f,
    },
    {   /* [1006] */
        /* x, y, z */ 3902.1868f, -8.485985f, 4353.3154f,
    },
    {   /* [1007] */
        /* x, y, z */ 3921.1929f, -8.485985f, 4355.3223f,
    },
    {   /* [1008] */
        /* x, y, z */ 3909.5283f, -8.485985f, 4333.8677f,
    },
    {   /* [1009] */
        /* x, y, z */ 3914.0708f, -8.485985f, 4334.3765f,
    },
    {   /* [1010] */
        /* x, y, z */ 3907.985f, -8.485985f, 4353.899f,
    },
    {   /* [1011] */
        /* x, y, z */ 3913.223f, -8.485985f, 4354.46f,
    },
    {   /* [1012] */
        /* x, y, z */ 3906.9707f, -8.485985f, 4363.285f,
    },
    {   /* [1013] */
        /* x, y, z */ 3912.113f, -8.485985f, 4363.8096f,
    },
    {   /* [1014] */
        /* x, y, z */ 3045.8428f, 0.0f, 3069.5427f,
    },
    {   /* [1015] */
        /* x, y, z */ 3049.3855f, 0.0f, 3074.7344f,
    },
    {   /* [1016] */
        /* x, y, z */ 3059.089f, 0.0f, 3088.2878f,
    },
    {   /* [1017] */
        /* x, y, z */ 3067.221f, 0.0f, 3097.3997f,
    },
    {   /* [1018] */
        /* x, y, z */ 3945.417f, -8.485985f, 4301.9287f,
    },
    {   /* [1019] */
        /* x, y, z */ 3913.1562f, -8.485985f, 4293.7876f,
    },
    {   /* [1020] */
        /* x, y, z */ 3908.568f, -8.485985f, 4292.63f,
    },
    {   /* [1021] */
        /* x, y, z */ 3867.248f, -7.0836263f, 4139.0327f,
    },
    {   /* [1022] */
        /* x, y, z */ 3862.7444f, -7.0865674f, 4141.045f,
    },
    {   /* [1023] */
        /* x, y, z */ 3872.8594f, -7.0808644f, 4136.546f,
    },
    {   /* [1024] */
        /* x, y, z */ 3895.2188f, -7.0681267f, 4126.1377f,
    },
    {   /* [1025] */
        /* x, y, z */ 3883.4558f, -7.8346043f, 4173.8706f,
    },
    {   /* [1026] */
        /* x, y, z */ 3879.3372f, -7.8385005f, 4175.712f,
    },
    {   /* [1027] */
        /* x, y, z */ 3887.5876f, -7.8310084f, 4172.022f,
    },
    {   /* [1028] */
        /* x, y, z */ 3911.019f, -7.813232f, 4161.642f,
    },
    {   /* [1029] */
        /* x, y, z */ 3892.0552f, -7.8279543f, 4170.0103f,
    },
    {   /* [1030] */
        /* x, y, z */ 3875.8372f, -7.078279f, 4135.269f,
    },
    {   /* [1031] */
        /* x, y, z */ 3919.0818f, -8.193453f, 4179.76f,
    },
    {   /* [1032] */
        /* x, y, z */ 3897.5417f, -8.224421f, 4189.458f,
    },
    {   /* [1033] */
        /* x, y, z */ 3893.217f, -8.230436f, 4191.4634f,
    },
    {   /* [1034] */
        /* x, y, z */ 3888.005f, -8.237108f, 4193.756f,
    },
    {   /* [1035] */
        /* x, y, z */ 3876.7761f, -7.147634f, 4137.368f,
    },
    {   /* [1036] */
        /* x, y, z */ 3873.844f, -7.1512704f, 4138.761f,
    },
    {   /* [1037] */
        /* x, y, z */ 3868.2751f, -7.1543055f, 4141.2427f,
    },
    {   /* [1038] */
        /* x, y, z */ 3863.8376f, -7.1586924f, 4143.2056f,
    },
    {   /* [1039] */
        /* x, y, z */ 3885.2869f, -7.5044227f, 4155.4077f,
    },
    {   /* [1040] */
        /* x, y, z */ 3882.2317f, -7.5266347f, 4156.792f,
    },
    {   /* [1041] */
        /* x, y, z */ 3876.6663f, -7.5311103f, 4159.2803f,
    },
    {   /* [1042] */
        /* x, y, z */ 3872.4043f, -7.535173f, 4161.2246f,
    },
    {   /* [1043] */
        /* x, y, z */ 3891.7087f, -8.485985f, 4374.331f,
    },
    {   /* [1044] */
        /* x, y, z */ 3889.416f, -8.485985f, 4401.333f,
    },
    {   /* [1045] */
        /* x, y, z */ 3060.5308f, 0.0f, 3066.4604f,
    },
    {   /* [1046] */
        /* x, y, z */ 3067.669f, 0.0f, 3075.8906f,
    },
    {   /* [1047] */
        /* x, y, z */ 3082.7007f, 0.0f, 3063.5415f,
    },
    {   /* [1048] */
        /* x, y, z */ 3071.2422f, -2.0f, 3006.521f,
    },
    {   /* [1049] */
        /* x, y, z */ 3059.6934f, -2.0f, 3008.9521f,
    },
    {   /* [1050] */
        /* x, y, z */ 3040.7273f, 0.0f, 3027.5164f,
    },
    {   /* [1051] */
        /* x, y, z */ 3019.8196f, 0.0f, 3034.3623f,
    },
    {   /* [1052] */
        /* x, y, z */ 3048.2083f, 0.0f, 3049.9192f,
    },
    {   /* [1053] */
        /* x, y, z */ 3042.0925f, 0.0f, 3084.1045f,
    },
    {   /* [1054] */
        /* x, y, z */ 3073.8923f, 0.0f, 3088.8716f,
    },
    {   /* [1055] */
        /* x, y, z */ 3060.2957f, 0.0f, 3106.233f,
    },
    {   /* [1056] */
        /* x, y, z */ 3092.5103f, 0.0f, 3105.615f,
    },
    {   /* [1057] */
        /* x, y, z */ 3079.704f, 0.0f, 3123.5696f,
    },
    {   /* [1058] */
        /* x, y, z */ 2978.5054f, 0.0f, 2988.2573f,
    },
    {   /* [1059] */
        /* x, y, z */ 3033.776f, 0.0f, 3431.6296f,
    },
    {   /* [1060] */
        /* x, y, z */ 3013.3528f, 0.0f, 3410.4812f,
    },
    {   /* [1061] */
        /* x, y, z */ 3004.2197f, 0.0f, 2965.6252f,
    },
    {   /* [1062] */
        /* x, y, z */ 3002.0657f, 0.0f, 2953.7207f,
    },
    {   /* [1063] */
        /* x, y, z */ 3007.9834f, 0.0f, 2968.4f,
    },
    {   /* [1064] */
        /* x, y, z */ 3197.4133f, 0.0f, 3232.7427f,
    },
    {   /* [1065] */
        /* x, y, z */ 3219.2808f, 0.0f, 3252.4895f,
    },
    {   /* [1066] */
        /* x, y, z */ 3043.624f, 0.0f, 3038.6516f,
    },
    {   /* [1067] */
        /* x, y, z */ 3052.983f, 0.0f, 3060.106f,
    },
    {   /* [1068] */
        /* x, y, z */ 3050.812f, 0.0f, 3095.749f,
    },
    {   /* [1069] */
        /* x, y, z */ 2971.1033f, 0.0f, 2961.9253f,
    },
    {   /* [1070] */
        /* x, y, z */ 3006.9214f, 0.0f, 3029.926f,
    },
    {   /* [1071] */
        /* x, y, z */ 2994.8125f, 0.0f, 3038.4302f,
    },
    {   /* [1072] */
        /* x, y, z */ 3019.9285f, 0.0f, 3044.3323f,
    },
    {   /* [1073] */
        /* x, y, z */ 3028.2554f, 0.0f, 3065.7698f,
    },
    {   /* [1074] */
        /* x, y, z */ 3022.094f, 0.0f, 3041.7922f,
    },
    {   /* [1075] */
        /* x, y, z */ 3039.035f, 0.0f, 3078.628f,
    },
    {   /* [1076] */
        /* x, y, z */ 3060.5308f, 0.0f, 3066.4604f,
    },
    {   /* [1077] */
        /* x, y, z */ 3067.669f, 0.0f, 3075.8906f,
    },
    {   /* [1078] */
        /* x, y, z */ 3067.498f, 0.0f, 3080.773f,
    },
    {   /* [1079] */
        /* x, y, z */ 3195.1497f, 0.0f, 3234.9558f,
    },
    {   /* [1080] */
        /* x, y, z */ 3217.0347f, 0.0f, 3254.6858f,
    },
    {   /* [1081] */
        /* x, y, z */ 3763.9197f, 0.0f, 3645.1768f,
    },
    {   /* [1082] */
        /* x, y, z */ 3762.4204f, 0.0f, 3650.7153f,
    },
    {   /* [1083] */
        /* x, y, z */ 3765.2363f, 0.0f, 3640.313f,
    },
    {   /* [1084] */
        /* x, y, z */ 3514.088f, 0.0f, 3518.4026f,
    },
    {   /* [1085] */
        /* x, y, z */ 3505.7239f, 0.0f, 3530.1396f,
    },
    {   /* [1086] */
        /* x, y, z */ 3507.9126f, 0.0f, 3527.0083f,
    },
    {   /* [1087] */
        /* x, y, z */ 3511.4514f, 0.0f, 3522.1025f,
    },
    {   /* [1088] */
        /* x, y, z */ 3402.415f, 0.0f, 3411.97f,
    },
    {   /* [1089] */
        /* x, y, z */ 3465.6006f, 0.0f, 3482.3335f,
    },
    {   /* [1090] */
        /* x, y, z */ 3237.862f, 0.0f, 3237.1973f,
    },
    {   /* [1091] */
        /* x, y, z */ 3086.217f, 0.0f, 3114.4375f,
    },
    {   /* [1092] */
        /* x, y, z */ 3083.1016f, 0.0f, 3118.8835f,
    },
    {   /* [1093] */
        /* x, y, z */ 3387.5693f, 0.0f, 3387.4666f,
    },
    {   /* [1094] */
        /* x, y, z */ 3378.953f, 0.0f, 3396.756f,
    },
    {   /* [1095] */
        /* x, y, z */ 3227.5828f, 0.0f, 3249.2576f,
    },
    {   /* [1096] */
        /* x, y, z */ 3224.4993f, 0.0f, 3252.8708f,
    },
    {   /* [1097] */
        /* x, y, z */ 3230.8652f, 0.0f, 3245.4111f,
    },
    {   /* [1098] */
        /* x, y, z */ 3237.8691f, 0.0f, 3237.2039f,
    },
    {   /* [1099] */
        /* x, y, z */ 3201.1145f, 0.0f, 3225.3738f,
    },
    {   /* [1100] */
        /* x, y, z */ 3197.8704f, 0.0f, 3228.849f,
    },
    {   /* [1101] */
        /* x, y, z */ 3204.6057f, 0.0f, 3221.634f,
    },
    {   /* [1102] */
        /* x, y, z */ 3212.0186f, 0.0f, 3213.6929f,
    },
    {   /* [1103] */
        /* x, y, z */ 3227.9202f, 0.0f, 3242.7446f,
    },
    {   /* [1104] */
        /* x, y, z */ 3221.4722f, 0.0f, 3250.14f,
    },
    {   /* [1105] */
        /* x, y, z */ 3024.0103f, 0.0f, 3047.9783f,
    },
    {   /* [1106] */
        /* x, y, z */ 3029.5654f, 0.0f, 3060.3074f,
    },
    {   /* [1107] */
        /* x, y, z */ 3038.771f, 0.0f, 3055.2393f,
    },
    {   /* [1108] */
        /* x, y, z */ 3033.8547f, 0.0f, 3043.1633f,
    },
    {   /* [1109] */
        /* x, y, z */ 3030.4487f, 0.0f, 3030.8892f,
    },
    {   /* [1110] */
        /* x, y, z */ 3018.9214f, 0.0f, 2966.283f,
    },
    {   /* [1111] */
        /* x, y, z */ 3029.391f, 0.0f, 2964.0854f,
    },
    {   /* [1112] */
        /* x, y, z */ 3378.4087f, 0.0f, 3399.161f,
    },
    {   /* [1113] */
        /* x, y, z */ 3371.7368f, 0.0f, 3389.0005f,
    },
    {   /* [1114] */
        /* x, y, z */ 3063.8748f, 0.0f, 3101.6565f,
    },
    {   /* [1115] */
        /* x, y, z */ 3055.1177f, 0.0f, 3091.9011f,
    },
    {   /* [1116] */
        /* x, y, z */ 3042.2358f, 0.0f, 3074.3682f,
    },
    {   /* [1117] */
        /* x, y, z */ 3034.064f, 0.0f, 3057.8154f,
    },
    {   /* [1118] */
        /* x, y, z */ 3028.9802f, 0.0f, 3045.4875f,
    },
    {   /* [1119] */
        /* x, y, z */ 3025.3376f, 0.0f, 3032.538f,
    },
    {   /* [1120] */
        /* x, y, z */ 3013.6426f, 0.0f, 2967.2944f,
    },
    {   /* [1121] */
        /* x, y, z */ 3004.2883f, 0.0f, 2947.8599f,
    },
    {   /* [1122] */
        /* x, y, z */ 3015.2268f, 0.0f, 2945.715f,
    },
    {   /* [1123] */
        /* x, y, z */ 3025.7285f, 0.0f, 2943.6558f,
    },
    {   /* [1124] */
        /* x, y, z */ 3009.9805f, 0.0f, 2946.7297f,
    },
    {   /* [1125] */
        /* x, y, z */ 3048.4194f, 0.0f, 3092.5537f,
    },
    {   /* [1126] */
        /* x, y, z */ 3056.2727f, 0.0f, 3065.5354f,
    },
    {   /* [1127] */
        /* x, y, z */ 3033.3005f, 0.0f, 3071.7878f,
    },
    {   /* [1128] */
        /* x, y, z */ 3021.1223f, 0.0f, 3042.9524f,
    },
    {   /* [1129] */
        /* x, y, z */ 3006.227f, 0.0f, 2967.077f,
    },
    {   /* [1130] */
        /* x, y, z */ 3003.2253f, 0.0f, 2951.026f,
    },
    {   /* [1131] */
        /* x, y, z */ 3007.3906f, 0.0f, 2964.966f,
    },
    {   /* [1132] */
        /* x, y, z */ 3018.2996f, 0.0f, 2962.8218f,
    },
    {   /* [1133] */
        /* x, y, z */ 2972.5696f, 0.0f, 2708.243f,
    },
    {   /* [1134] */
        /* x, y, z */ 2961.5557f, 0.0f, 2710.318f,
    },
    {   /* [1135] */
        /* x, y, z */ 2983.167f, 0.0f, 2706.2463f,
    },
    {   /* [1136] */
        /* x, y, z */ 2969.1448f, 0.0f, 2719.6294f,
    },
    {   /* [1137] */
        /* x, y, z */ 2974.4292f, 0.0f, 2718.5955f,
    },
    {   /* [1138] */
        /* x, y, z */ 2963.432f, 0.0f, 2720.747f,
    },
    {   /* [1139] */
        /* x, y, z */ 2985.0098f, 0.0f, 2716.5251f,
    },
    {   /* [1140] */
        /* x, y, z */ 2919.0583f, 0.0f, 2543.172f,
    },
    {   /* [1141] */
        /* x, y, z */ 2913.486f, 0.0f, 2545.1733f,
    },
    {   /* [1142] */
        /* x, y, z */ 2924.0073f, 0.0f, 2541.4502f,
    },
    {   /* [1143] */
        /* x, y, z */ 2782.4094f, 0.0f, 2552.0657f,
    },
    {   /* [1144] */
        /* x, y, z */ 2739.2227f, 0.0f, 2442.6873f,
    },
    {   /* [1145] */
        /* x, y, z */ 2488.9502f, 0.0f, 1980.793f,
    },
    {   /* [1146] */
        /* x, y, z */ 2483.3945f, 0.0f, 1983.3778f,
    },
    {   /* [1147] */
        /* x, y, z */ 2494.5247f, 0.0f, 1978.1787f,
    },
    {   /* [1148] */
        /* x, y, z */ 2480.8184f, 0.0f, 1977.7386f,
    },
    {   /* [1149] */
        /* x, y, z */ 2492.4268f, 0.0f, 1972.2067f,
    },
    {   /* [1150] */
        /* x, y, z */ 2497.5195f, 0.0f, 1969.7736f,
    },
    {   /* [1151] */
        /* x, y, z */ 2322.005f, 0.0f, 1550.3574f,
    },
    {   /* [1152] */
        /* x, y, z */ 2316.035f, 0.0f, 1549.3068f,
    },
    {   /* [1153] */
        /* x, y, z */ 2338.4504f, 0.0f, 1553.1718f,
    },
    {   /* [1154] */
        /* x, y, z */ 2333.1775f, 0.0f, 1605.4575f,
    },
    {   /* [1155] */
        /* x, y, z */ 2327.257f, 0.0f, 1551.3054f,
    },
    {   /* [1156] */
        /* x, y, z */ 1857.7623f, 0.0f, 788.35315f,
    },
    {   /* [1157] */
        /* x, y, z */ 1855.1487f, 0.0f, 799.26044f,
    },
    {   /* [1158] */
        /* x, y, z */ 1666.9905f, 0.0f, 746.5503f,
    },
    {   /* [1159] */
        /* x, y, z */ 1668.3073f, 0.0f, 741.2835f,
    },
    {   /* [1160] */
        /* x, y, z */ 1665.5923f, 0.0f, 752.14325f,
    },
    {   /* [1161] */
        /* x, y, z */ 1670.9211f, 0.0f, 730.8282f,
    },
    {   /* [1162] */
        /* x, y, z */ 1654.6781f, 0.0f, 749.42523f,
    },
    {   /* [1163] */
        /* x, y, z */ 1657.381f, 0.0f, 738.56384f,
    },
    {   /* [1164] */
        /* x, y, z */ 1288.488f, 0.0f, 617.13885f,
    },
    {   /* [1165] */
        /* x, y, z */ 1293.6692f, 0.0f, 607.23517f,
    },
    {   /* [1166] */
        /* x, y, z */ 1288.4855f, 0.0f, 617.14374f,
    },
    {   /* [1167] */
        /* x, y, z */ 940.9731f, 0.0f, 410.959f,
    },
    {   /* [1168] */
        /* x, y, z */ 935.87946f, 0.0f, 420.9173f,
    },
    {   /* [1169] */
        /* x, y, z */ 915.30945f, 0.0f, 396.7134f,
    },
    {   /* [1170] */
        /* x, y, z */ 912.6655f, 0.0f, 401.49863f,
    },
    {   /* [1171] */
        /* x, y, z */ 909.9006f, 0.0f, 406.50278f,
    },
    {   /* [1172] */
        /* x, y, z */ 920.5387f, 0.0f, 387.24905f,
    },
    {   /* [1173] */
        /* x, y, z */ 846.4191f, 0.0f, 358.5647f,
    },
    {   /* [1174] */
        /* x, y, z */ 842.1151f, 0.0f, 368.89426f,
    },
    {   /* [1175] */
        /* x, y, z */ 822.17523f, 0.0f, 351.34317f,
    },
    {   /* [1176] */
        /* x, y, z */ 819.6516f, 0.0f, 356.47418f,
    },
    {   /* [1177] */
        /* x, y, z */ 824.5859f, 0.0f, 346.44196f,
    },
    {   /* [1178] */
        /* x, y, z */ 829.38654f, 0.0f, 336.68127f,
    },
    {   /* [1179] */
        /* x, y, z */ 766.3852f, -0.0009700753f, 315.65945f,
    },
    {   /* [1180] */
        /* x, y, z */ 770.60406f, -0.0012495621f, 305.18396f,
    },
    {   /* [1181] */
        /* x, y, z */ 761.8893f, -0.00067596626f, 326.82278f,
    },
    {   /* [1182] */
        /* x, y, z */ 4000.5056f, 0.0f, 3741.6985f,
    },
    {   /* [1183] */
        /* x, y, z */ 3983.6611f, 0.0f, 3735.3584f,
    },
    {   /* [1184] */
        /* x, y, z */ 2905.5632f, 0.0f, 2485.1978f,
    },
    {   /* [1185] */
        /* x, y, z */ 2408.6494f, 0.0f, 787.18353f,
    },
    {   /* [1186] */
        /* x, y, z */ 2444.7078f, 0.0f, 783.11957f,
    },
    {   /* [1187] */
        /* x, y, z */ 4320.9927f, -8.485985f, 4495.68f,
    },
    {   /* [1188] */
        /* x, y, z */ 4322.2646f, -8.485985f, 4490.0835f,
    },
    {   /* [1189] */
        /* x, y, z */ 4323.3677f, -8.485985f, 4485.2314f,
    },
    {   /* [1190] */
        /* x, y, z */ 4325.827f, -8.485985f, 4474.41f,
    },
    {   /* [1191] */
        /* x, y, z */ 4316.4165f, -8.485985f, 4494.542f,
    },
    {   /* [1192] */
        /* x, y, z */ 4318.7163f, -8.485985f, 4484.073f,
    },
    {   /* [1193] */
        /* x, y, z */ 4292.4375f, -8.485985f, 4488.577f,
    },
    {   /* [1194] */
        /* x, y, z */ 4293.797f, -8.485985f, 4483.0044f,
    },
    {   /* [1195] */
        /* x, y, z */ 4294.978f, -8.485985f, 4478.161f,
    },
    {   /* [1196] */
        /* x, y, z */ 4297.609f, -8.485985f, 4467.374f,
    },
    {   /* [1197] */
        /* x, y, z */ 4113.414f, -8.485985f, 4432.941f,
    },
    {   /* [1198] */
        /* x, y, z */ 4116.1577f, -8.485985f, 4422.1294f,
    },
    {   /* [1199] */
        /* x, y, z */ 4110.7637f, -8.485985f, 4443.3857f,
    },
    {   /* [1200] */
        /* x, y, z */ 4112.171f, -8.485985f, 4437.84f,
    },
    {   /* [1201] */
        /* x, y, z */ 3834.5574f, 0.0f, 3671.5828f,
    },
    {   /* [1202] */
        /* x, y, z */ 3832.5042f, 0.0f, 3676.8953f,
    },
    {   /* [1203] */
        /* x, y, z */ 3836.3855f, 0.0f, 3666.8516f,
    },
    {   /* [1204] */
        /* x, y, z */ 3840.4385f, 0.0f, 3656.3638f,
    },
    {   /* [1205] */
        /* x, y, z */ 3803.857f, 0.0f, 3659.6877f,
    },
    {   /* [1206] */
        /* x, y, z */ 3801.832f, 0.0f, 3664.9983f,
    },
    {   /* [1207] */
        /* x, y, z */ 3805.664f, 0.0f, 3654.9473f,
    },
    {   /* [1208] */
        /* x, y, z */ 3809.7002f, 0.0f, 3644.361f,
    },
    {   /* [1209] */
        /* x, y, z */ 3817.4487f, 0.0f, 3671.0557f,
    },
    {   /* [1210] */
        /* x, y, z */ 3821.2634f, 0.0f, 3660.992f,
    },
    {   /* [1211] */
        /* x, y, z */ 2345.0874f, 0.0f, 1418.4596f,
    },
    {   /* [1212] */
        /* x, y, z */ 2350.3936f, 0.0f, 1419.4006f,
    },
    {   /* [1213] */
        /* x, y, z */ 2361.3042f, 0.0f, 1421.3354f,
    },
    {   /* [1214] */
        /* x, y, z */ 2339.2612f, 0.0f, 1417.4264f,
    },
    {   /* [1215] */
        /* x, y, z */ 2351.2063f, 0.0f, 1414.8496f,
    },
    {   /* [1216] */
        /* x, y, z */ 2340.05f, 0.0f, 1412.9417f,
    },
    {   /* [1217] */
        /* x, y, z */ 2348.2178f, 0.0f, 1400.5526f,
    },
    {   /* [1218] */
        /* x, y, z */ 2353.537f, 0.0f, 1401.4579f,
    },
    {   /* [1219] */
        /* x, y, z */ 2342.403f, 0.0f, 1399.5629f,
    },
    {   /* [1220] */
        /* x, y, z */ 2374.686f, 0.0f, 1249.1455f,
    },
    {   /* [1221] */
        /* x, y, z */ 2380.0515f, 0.0f, 1250.1188f,
    },
    {   /* [1222] */
        /* x, y, z */ 2390.6995f, 0.0f, 1252.0502f,
    },
    {   /* [1223] */
        /* x, y, z */ 2369.0386f, 0.0f, 1248.1211f,
    },
    {   /* [1224] */
        /* x, y, z */ 2380.8179f, 0.0f, 1245.744f,
    },
    {   /* [1225] */
        /* x, y, z */ 2369.7903f, 0.0f, 1243.813f,
    },
    {   /* [1226] */
        /* x, y, z */ 2377.3557f, 0.0f, 1233.8737f,
    },
    {   /* [1227] */
        /* x, y, z */ 2382.709f, 0.0f, 1234.9495f,
    },
    {   /* [1228] */
        /* x, y, z */ 2393.2979f, 0.0f, 1237.0774f,
    },
    {   /* [1229] */
        /* x, y, z */ 2371.7192f, 0.0f, 1232.741f,
    },
    {   /* [1230] */
        /* x, y, z */ 2211.5435f, 0.0f, 832.6173f,
    },
    {   /* [1231] */
        /* x, y, z */ 2210.9634f, 0.0f, 826.8809f,
    },
    {   /* [1232] */
        /* x, y, z */ 2210.4521f, 0.0f, 821.82434f,
    },
    {   /* [1233] */
        /* x, y, z */ 2209.873f, 0.0f, 816.0989f,
    },
    {   /* [1234] */
        /* x, y, z */ 2208.0603f, 0.0f, 798.1718f,
    },
    {   /* [1235] */
        /* x, y, z */ 2189.757f, 0.0f, 835.0457f,
    },
    {   /* [1236] */
        /* x, y, z */ 2189.204f, 0.0f, 829.30145f,
    },
    {   /* [1237] */
        /* x, y, z */ 2188.7178f, 0.0f, 824.24805f,
    },
    {   /* [1238] */
        /* x, y, z */ 2188.1665f, 0.0f, 818.51855f,
    },
    {   /* [1239] */
        /* x, y, z */ 2186.4426f, 0.0f, 800.6054f,
    },
    {   /* [1240] */
        /* x, y, z */ 2186.425f, 0.0f, 800.42236f,
    },
    {   /* [1241] */
        /* x, y, z */ 2201.1538f, 0.0f, 833.7754f,
    },
    {   /* [1242] */
        /* x, y, z */ 2199.4824f, 0.0f, 817.25714f,
    },
    {   /* [1243] */
        /* x, y, z */ 4321.042f, -8.485985f, 4473.217f,
    },
    {   /* [1244] */
        /* x, y, z */ 3894.1028f, -8.485985f, 4393.8027f,
    },
    {   /* [1245] */
        /* x, y, z */ 3974.8496f, 0.0f, 3732.0417f,
    },
    {   /* [1246] */
        /* x, y, z */ 3972.0505f, 0.0f, 3730.9673f,
    },
    {   /* [1247] */
        /* x, y, z */ 3988.0122f, 0.0f, 3711.782f,
    },
    {   /* [1248] */
        /* x, y, z */ 3825.348f, 0.0f, 3650.4834f,
    },
    {   /* [1249] */
        /* x, y, z */ 3732.8875f, 0.0f, 3642.102f,
    },
    {   /* [1250] */
        /* x, y, z */ 3495.8608f, 0.0f, 3522.3813f,
    },
    {   /* [1251] */
        /* x, y, z */ 3479.3955f, 0.0f, 3474.0974f,
    },
    {   /* [1252] */
        /* x, y, z */ 3227.8887f, 0.0f, 3242.716f,
    },
    {   /* [1253] */
        /* x, y, z */ 3235.0032f, 0.0f, 3234.5972f,
    },
    {   /* [1254] */
        /* x, y, z */ 3065.367f, 0.0f, 3077.8882f,
    },
    {   /* [1255] */
        /* x, y, z */ 3056.8782f, 0.0f, 3085.1997f,
    },
    {   /* [1256] */
        /* x, y, z */ 3028.737f, 0.0f, 2960.4368f,
    },
    {   /* [1257] */
        /* x, y, z */ 3018.2688f, 0.0f, 2962.6504f,
    },
    {   /* [1258] */
        /* x, y, z */ 2907.6963f, 0.0f, 2491.6477f,
    },
    {   /* [1259] */
        /* x, y, z */ 2909.2576f, 0.0f, 2496.3489f,
    },
    {   /* [1260] */
        /* x, y, z */ 2924.8232f, 0.0f, 2508.9434f,
    },
    {   /* [1261] */
        /* x, y, z */ 2914.6384f, 0.0f, 2512.5564f,
    },
    {   /* [1262] */
        /* x, y, z */ 2787.695f, 0.0f, 2462.812f,
    },
    {   /* [1263] */
        /* x, y, z */ 2813.9258f, 0.0f, 2528.391f,
    },
    {   /* [1264] */
        /* x, y, z */ 2815.451f, 0.0f, 2532.6665f,
    },
    {   /* [1265] */
        /* x, y, z */ 2598.4512f, 0.0f, 2239.7456f,
    },
    {   /* [1266] */
        /* x, y, z */ 2335.9138f, 0.0f, 1657.9457f,
    },
    {   /* [1267] */
        /* x, y, z */ 2344.1287f, 0.0f, 1676.4539f,
    },
    {   /* [1268] */
        /* x, y, z */ 2362.1096f, 0.0f, 1416.7202f,
    },
    {   /* [1269] */
        /* x, y, z */ 2391.467f, 0.0f, 1247.6271f,
    },
    {   /* [1270] */
        /* x, y, z */ 2367.6904f, 0.0f, 1246.0529f,
    },
    {   /* [1271] */
        /* x, y, z */ 2197.5989f, 0.0f, 799.3495f,
    },
    {   /* [1272] */
        /* x, y, z */ 2025.7795f, -0.25f, 860.73096f,
    },
    {   /* [1273] */
        /* x, y, z */ 2008.635f, -0.25f, 819.4816f,
    },
    {   /* [1274] */
        /* x, y, z */ 2037.235f, -0.25f, 824.96124f,
    },
    {   /* [1275] */
        /* x, y, z */ 2004.9136f, -0.25f, 844.0871f,
    },
    {   /* [1276] */
        /* x, y, z */ 2029.308f, -0.25f, 849.4533f,
    },
    {   /* [1277] */
        /* x, y, z */ 2031.0968f, -0.25f, 843.80005f,
    },
    {   /* [1278] */
        /* x, y, z */ 2425.4473f, 0.0f, 810.5034f,
    },
    {   /* [1279] */
        /* x, y, z */ 2427.0579f, 0.0f, 785.30164f,
    },
    {   /* [1280] */
        /* x, y, z */ 2426.621f, 0.0f, 792.1374f,
    },
    {   /* [1281] */
        /* x, y, z */ 2407.9878f, 0.0f, 831.14465f,
    },
    {   /* [1282] */
        /* x, y, z */ 1860.3041f, 0.0f, 777.8731f,
    },
    {   /* [1283] */
        /* x, y, z */ 1858.5413f, 0.0f, 801.8638f,
    },
    {   /* [1284] */
        /* x, y, z */ 1839.4781f, 0.0f, 797.1149f,
    },
    {   /* [1285] */
        /* x, y, z */ 1660.063f, 0.0f, 728.07275f,
    },
    {   /* [1286] */
        /* x, y, z */ 1655.843f, 0.0f, 752.06616f,
    },
    {   /* [1287] */
        /* x, y, z */ 1639.8125f, 0.0f, 747.84076f,
    },
    {   /* [1288] */
        /* x, y, z */ 1479.3442f, 0.0f, 707.72375f,
    },
    {   /* [1289] */
        /* x, y, z */ 1298.4786f, 0.0f, 597.5451f,
    },
    {   /* [1290] */
        /* x, y, z */ 1291.345f, 0.0f, 620.63837f,
    },
    {   /* [1291] */
        /* x, y, z */ 1275.0226f, 0.0f, 612.1941f,
    },
    {   /* [1292] */
        /* x, y, z */ 931.85626f, 0.0f, 420.0894f,
    },
    {   /* [1293] */
        /* x, y, z */ 910.48474f, 0.0f, 408.2185f,
    },
    {   /* [1294] */
        /* x, y, z */ 945.70074f, 0.0f, 401.204f,
    },
    {   /* [1295] */
        /* x, y, z */ 850.73224f, 0.0f, 348.51178f,
    },
    {   /* [1296] */
        /* x, y, z */ 846.48f, 0.0f, 358.5985f,
    },
    {   /* [1297] */
        /* x, y, z */ 824.2679f, 0.0f, 360.9086f,
    },
    {   /* [1298] */
        /* x, y, z */ 530.4644f, -4.500144f, 161.60023f,
    },
    {   /* [1299] */
        /* x, y, z */ 527.833f, -1.6679626f, 254.9734f,
    },
    {   /* [1300] */
        /* x, y, z */ 422.45767f, 0.0f, 356.99747f,
    },
    {   /* [1301] */
        /* x, y, z */ 546.5661f, 0.0f, 356.43335f,
    },
    {   /* [1302] */
        /* x, y, z */ 543.92975f, 0.0f, 369.65878f,
    },
    {   /* [1303] */
        /* x, y, z */ 423.51337f, 0.0f, 371.2715f,
    },
    {   /* [1304] */
        /* x, y, z */ 541.2944f, 0.0f, 382.87912f,
    },
    {   /* [1305] */
        /* x, y, z */ 424.57077f, 0.0f, 385.5686f,
    },
    {   /* [1306] */
        /* x, y, z */ 438.41956f, 0.0f, 298.60992f,
    },
    {   /* [1307] */
        /* x, y, z */ 442.67288f, 0.0f, 356.90558f,
    },
    {   /* [1308] */
        /* x, y, z */ 3927.135f, -8.485985f, 4308.4473f,
    },
    {   /* [1309] */
        /* x, y, z */ 3923.3247f, -8.485985f, 4307.5435f,
    },
    {   /* [1310] */
        /* x, y, z */ 3917.0828f, -8.485985f, 4305.972f,
    },
    {   /* [1311] */
        /* x, y, z */ 3912.5564f, -8.485985f, 4304.8745f,
    },
    {   /* [1312] */
        /* x, y, z */ 3907.363f, -8.485985f, 4303.6147f,
    },
    {   /* [1313] */
        /* x, y, z */ 3968.584f, 0.0f, 3741.6997f,
    },
    {   /* [1314] */
        /* x, y, z */ 3977.4507f, 0.0f, 3744.9543f,
    },
    {   /* [1315] */
        /* x, y, z */ 3973.0537f, 0.0f, 3743.3403f,
    },
    {   /* [1316] */
        /* x, y, z */ 3959.1392f, 0.0f, 3738.2327f,
    },
    {   /* [1317] */
        /* x, y, z */ 3967.706f, 0.0f, 3760.0076f,
    },
    {   /* [1318] */
        /* x, y, z */ 3956.2168f, 0.0f, 3752.4133f,
    },
    {   /* [1319] */
        /* x, y, z */ 3960.0151f, 0.0f, 3754.942f,
    },
    {   /* [1320] */
        /* x, y, z */ 3963.8672f, 0.0f, 3757.479f,
    },
    {   /* [1321] */
        /* x, y, z */ 3951.8013f, 0.0f, 3749.532f,
    },
    {   /* [1322] */
        /* x, y, z */ 3951.7947f, 0.0f, 3716.9734f,
    },
    {   /* [1323] */
        /* x, y, z */ 3949.9055f, 0.0f, 3722.3508f,
    },
    {   /* [1324] */
        /* x, y, z */ 3953.4756f, 0.0f, 3712.1897f,
    },
    {   /* [1325] */
        /* x, y, z */ 3957.1484f, 0.0f, 3701.736f,
    },
    {   /* [1326] */
        /* x, y, z */ 3744.9873f, 0.0f, 3621.2156f,
    },
    {   /* [1327] */
        /* x, y, z */ 3743.2354f, 0.0f, 3632.5217f,
    },
    {   /* [1328] */
        /* x, y, z */ 3742.4553f, 0.0f, 3637.555f,
    },
    {   /* [1329] */
        /* x, y, z */ 3741.5588f, 0.0f, 3643.34f,
    },
    {   /* [1330] */
        /* x, y, z */ 3735.457f, 0.0f, 3617.8445f,
    },
    {   /* [1331] */
        /* x, y, z */ 3509.7134f, 0.0f, 3514.0037f,
    },
    {   /* [1332] */
        /* x, y, z */ 3519.2017f, 0.0f, 3521.468f,
    },
    {   /* [1333] */
        /* x, y, z */ 3510.8643f, 0.0f, 3533.2283f,
    },
    {   /* [1334] */
        /* x, y, z */ 3513.0457f, 0.0f, 3530.085f,
    },
    {   /* [1335] */
        /* x, y, z */ 3516.5732f, 0.0f, 3525.1755f,
    },
    {   /* [1336] */
        /* x, y, z */ 3520.6064f, 0.0f, 3509.216f,
    },
    {   /* [1337] */
        /* x, y, z */ 3517.2854f, 0.0f, 3513.8962f,
    },
    {   /* [1338] */
        /* x, y, z */ 3514.6091f, 0.0f, 3511.051f,
    },
    {   /* [1339] */
        /* x, y, z */ 3498.9087f, 0.0f, 3528.3271f,
    },
    {   /* [1340] */
        /* x, y, z */ 3390.555f, 0.0f, 3401.189f,
    },
    {   /* [1341] */
        /* x, y, z */ 3386.9683f, 0.0f, 3405.0808f,
    },
    {   /* [1342] */
        /* x, y, z */ 3391.7725f, 0.0f, 3391.3594f,
    },
    {   /* [1343] */
        /* x, y, z */ 3386.1865f, 0.0f, 3397.218f,
    },
    {   /* [1344] */
        /* x, y, z */ 3382.7275f, 0.0f, 3401.0015f,
    },
    {   /* [1345] */
        /* x, y, z */ 3396.7805f, 0.0f, 3377.6265f,
    },
    {   /* [1346] */
        /* x, y, z */ 3252.965f, 0.0f, 3265.4082f,
    },
    {   /* [1347] */
        /* x, y, z */ 3249.5508f, 0.0f, 3269.1965f,
    },
    {   /* [1348] */
        /* x, y, z */ 3246.345f, 0.0f, 3272.7537f,
    },
    {   /* [1349] */
        /* x, y, z */ 3235.3088f, 0.0f, 3249.432f,
    },
    {   /* [1350] */
        /* x, y, z */ 3232.0361f, 0.0f, 3253.2998f,
    },
    {   /* [1351] */
        /* x, y, z */ 3228.9622f, 0.0f, 3256.9329f,
    },
    {   /* [1352] */
        /* x, y, z */ 3063.4824f, 0.0f, 3093.2107f,
    },
    {   /* [1353] */
        /* x, y, z */ 3059.4783f, 0.0f, 3096.7588f,
    },
    {   /* [1354] */
        /* x, y, z */ 3055.1748f, 0.0f, 3100.5718f,
    },
    {   /* [1355] */
        /* x, y, z */ 2914.4055f, 0.0f, 2523.2761f,
    },
    {   /* [1356] */
        /* x, y, z */ 2917.8083f, 0.0f, 2522.2542f,
    },
    {   /* [1357] */
        /* x, y, z */ 2907.2075f, 0.0f, 2525.8682f,
    },
    {   /* [1358] */
        /* x, y, z */ 2915.9668f, 0.0f, 2516.5515f,
    },
    {   /* [1359] */
        /* x, y, z */ 2912.5107f, 0.0f, 2517.5798f,
    },
    {   /* [1360] */
        /* x, y, z */ 2905.3472f, 0.0f, 2520.148f,
    },
    {   /* [1361] */
        /* x, y, z */ 2926.1716f, 0.0f, 2513.0955f,
    },
    {   /* [1362] */
        /* x, y, z */ 2827.794f, 0.0f, 2530.7288f,
    },
    {   /* [1363] */
        /* x, y, z */ 2829.4414f, 0.0f, 2535.971f,
    },
    {   /* [1364] */
        /* x, y, z */ 2831.166f, 0.0f, 2541.458f,
    },
    {   /* [1365] */
        /* x, y, z */ 2817.6567f, 0.0f, 2519.4788f,
    },
    {   /* [1366] */
        /* x, y, z */ 2822.038f, 0.0f, 2532.7095f,
    },
    {   /* [1367] */
        /* x, y, z */ 2823.719f, 0.0f, 2537.9495f,
    },
    {   /* [1368] */
        /* x, y, z */ 2825.4746f, 0.0f, 2543.4233f,
    },
    {   /* [1369] */
        /* x, y, z */ 2820.4575f, 0.0f, 2527.7817f,
    },
    {   /* [1370] */
        /* x, y, z */ 2807.4783f, 0.0f, 2511.6296f,
    },
    {   /* [1371] */
        /* x, y, z */ 2787.6873f, 0.0f, 2520.4788f,
    },
    {   /* [1372] */
        /* x, y, z */ 2783.0608f, 0.0f, 2522.5474f,
    },
    {   /* [1373] */
        /* x, y, z */ 2778.401f, 0.0f, 2524.631f,
    },
    {   /* [1374] */
        /* x, y, z */ 2773.137f, 0.0f, 2526.9849f,
    },
    {   /* [1375] */
        /* x, y, z */ 2797.0847f, 0.0f, 2528.3125f,
    },
    {   /* [1376] */
        /* x, y, z */ 2777.0684f, 0.0f, 2537.6184f,
    },
    {   /* [1377] */
        /* x, y, z */ 2776.4727f, 0.0f, 2434.8823f,
    },
    {   /* [1378] */
        /* x, y, z */ 2756.7188f, 0.0f, 2443.0242f,
    },
    {   /* [1379] */
        /* x, y, z */ 2746.519f, 0.0f, 2447.1147f,
    },
    {   /* [1380] */
        /* x, y, z */ 2750.7932f, 0.0f, 2445.3694f,
    },
    {   /* [1381] */
        /* x, y, z */ 2741.667f, 0.0f, 2449.0962f,
    },
    {   /* [1382] */
        /* x, y, z */ 2744.173f, 0.0f, 2384.468f,
    },
    {   /* [1383] */
        /* x, y, z */ 2591.9963f, 0.0f, 2225.134f,
    },
    {   /* [1384] */
        /* x, y, z */ 2599.3313f, 0.0f, 2234.683f,
    },
    {   /* [1385] */
        /* x, y, z */ 2615.5676f, 0.0f, 2228.7832f,
    },
    {   /* [1386] */
        /* x, y, z */ 2488.252f, 0.0f, 1939.3561f,
    },
    {   /* [1387] */
        /* x, y, z */ 2465.1956f, 0.0f, 1954.2206f,
    },
    {   /* [1388] */
        /* x, y, z */ 2477.3984f, 0.0f, 1979.39f,
    },
    {   /* [1389] */
        /* x, y, z */ 2334.3318f, 0.0f, 1610.4319f,
    },
    {   /* [1390] */
        /* x, y, z */ 2329.6719f, 0.0f, 1612.5265f,
    },
    {   /* [1391] */
        /* x, y, z */ 2325.0232f, 0.0f, 1614.616f,
    },
    {   /* [1392] */
        /* x, y, z */ 2319.776f, 0.0f, 1616.9746f,
    },
    {   /* [1393] */
        /* x, y, z */ 2340.4663f, 0.0f, 1602.0062f,
    },
    {   /* [1394] */
        /* x, y, z */ 2332.356f, 0.0f, 1552.1555f,
    },
    {   /* [1395] */
        /* x, y, z */ 2341.1611f, 0.0f, 1606.4789f,
    },
    {   /* [1396] */
        /* x, y, z */ 2349.4727f, 0.0f, 1424.6508f,
    },
    {   /* [1397] */
        /* x, y, z */ 2344.1804f, 0.0f, 1423.6427f,
    },
    {   /* [1398] */
        /* x, y, z */ 2338.3616f, 0.0f, 1422.5344f,
    },
    {   /* [1399] */
        /* x, y, z */ 2373.3445f, 0.0f, 1256.82f,
    },
    {   /* [1400] */
        /* x, y, z */ 2378.7139f, 0.0f, 1257.7538f,
    },
    {   /* [1401] */
        /* x, y, z */ 2367.682f, 0.0f, 1255.8351f,
    },
    {   /* [1402] */
        /* x, y, z */ 2387.9695f, 0.0f, 812.9255f,
    },
    {   /* [1403] */
        /* x, y, z */ 2387.3564f, 0.0f, 807.21735f,
    },
    {   /* [1404] */
        /* x, y, z */ 2386.8132f, 0.0f, 802.15857f,
    },
    {   /* [1405] */
        /* x, y, z */ 2386.201f, 0.0f, 796.4584f,
    },
    {   /* [1406] */
        /* x, y, z */ 2218.9258f, 0.0f, 831.79376f,
    },
    {   /* [1407] */
        /* x, y, z */ 2218.299f, 0.0f, 826.0632f,
    },
    {   /* [1408] */
        /* x, y, z */ 2217.7463f, 0.0f, 821.00995f,
    },
    {   /* [1409] */
        /* x, y, z */ 2217.1208f, 0.0f, 815.29095f,
    },
    {   /* [1410] */
        /* x, y, z */ 2049.6492f, -0.25f, 854.4571f,
    },
    {   /* [1411] */
        /* x, y, z */ 2049.2869f, -0.25f, 848.71295f,
    },
    {   /* [1412] */
        /* x, y, z */ 2048.983f, -0.25f, 843.89307f,
    },
    {   /* [1413] */
        /* x, y, z */ 2048.6873f, -0.25f, 839.20404f,
    },
    {   /* [1414] */
        /* x, y, z */ 2048.3042f, -0.25f, 833.1307f,
    },
    {   /* [1415] */
        /* x, y, z */ 2047.1786f, -0.25f, 815.27936f,
    },
    {   /* [1416] */
        /* x, y, z */ 2055.2744f, -0.24138333f, 848.21387f,
    },
    {   /* [1417] */
        /* x, y, z */ 2054.9717f, -0.24408725f, 843.397f,
    },
    {   /* [1418] */
        /* x, y, z */ 2055.6072f, -0.23841363f, 853.5103f,
    },
    {   /* [1419] */
        /* x, y, z */ 2054.6782f, -0.24679716f, 838.7226f,
    },
    {   /* [1420] */
        /* x, y, z */ 2054.3367f, -0.25f, 833.2879f,
    },
    {   /* [1421] */
        /* x, y, z */ 1022.07806f, 0.0f, 450.27106f,
    },
    {   /* [1422] */
        /* x, y, z */ 1049.332f, 0.0f, 470.42654f,
    },
    {   /* [1423] */
        /* x, y, z */ 948.969f, 0.0f, 421.63553f,
    },
    {   /* [1424] */
        /* x, y, z */ 946.4315f, 0.0f, 426.77722f,
    },
    {   /* [1425] */
        /* x, y, z */ 951.3868f, 0.0f, 416.73624f,
    },
    {   /* [1426] */
        /* x, y, z */ 777.7173f, -0.00024439278f, 321.4046f,
    },
    {   /* [1427] */
        /* x, y, z */ 775.4491f, -0.00011593804f, 326.76135f,
    },
    {   /* [1428] */
        /* x, y, z */ 773.0193f, 0.0f, 332.49985f,
    },
    {   /* [1429] */
        /* x, y, z */ 685.83405f, -0.010093663f, 274.46875f,
    },
    {   /* [1430] */
        /* x, y, z */ 680.8804f, -0.008298318f, 284.74448f,
    },
    {   /* [1431] */
        /* x, y, z */ 675.1511f, -0.006212325f, 296.6291f,
    },
    {   /* [1432] */
        /* x, y, z */ 493.9635f, -4.501126f, 155.60277f,
    },
    {   /* [1433] */
        /* x, y, z */ 505.2297f, -4.500597f, 155.61143f,
    },
    {   /* [1434] */
        /* x, y, z */ 529.42847f, -4.5001435f, 155.63007f,
    },
    {   /* [1435] */
        /* x, y, z */ 506.60657f, -4.500672f, 163.66736f,
    },
    {   /* [1436] */
        /* x, y, z */ 511.99692f, -2.0820665f, 243.79352f,
    },
    {   /* [1437] */
        /* x, y, z */ 542.26917f, -1.8560183f, 248.81021f,
    },
    {   /* [1438] */
        /* x, y, z */ 542.2704f, -1.8555882f, 248.81976f,
    },
    {   /* [1439] */
        /* x, y, z */ 535.76385f, -2.0666394f, 243.26604f,
    },
    {   /* [1440] */
        /* x, y, z */ 4109.0034f, -8.485985f, 4420.3457f,
    },
    {   /* [1441] */
        /* x, y, z */ 4106.411f, -8.485985f, 4431.197f,
    },
    {   /* [1442] */
        /* x, y, z */ 4105.236f, -8.485985f, 4436.115f,
    },
    {   /* [1443] */
        /* x, y, z */ 4103.9067f, -8.485985f, 4441.68f,
    },
    {   /* [1444] */
        /* x, y, z */ 3933.1428f, -8.485985f, 4265.547f,
    },
    {   /* [1445] */
        /* x, y, z */ 3928.082f, -8.485985f, 4264.3f,
    },
    {   /* [1446] */
        /* x, y, z */ 3928.4377f, -8.485985f, 4297.7026f,
    },
    {   /* [1447] */
        /* x, y, z */ 3924.686f, -8.485985f, 4296.7373f,
    },
    {   /* [1448] */
        /* x, y, z */ 3881.3762f, -7.0753775f, 4132.6597f,
    },
    {   /* [1449] */
        /* x, y, z */ 3869.2505f, -6.5159607f, 4105.7134f,
    },
    {   /* [1450] */
        /* x, y, z */ 3955.2583f, 0.0f, 3707.1155f,
    },
    {   /* [1451] */
        /* x, y, z */ 3991.6194f, 0.0f, 3712.8352f,
    },
    {   /* [1452] */
        /* x, y, z */ 3984.525f, 0.0f, 3715.9736f,
    },
    {   /* [1453] */
        /* x, y, z */ 3965.8867f, 0.0f, 3740.6755f,
    },
    {   /* [1454] */
        /* x, y, z */ 3957.5173f, 0.0f, 3753.279f,
    },
    {   /* [1455] */
        /* x, y, z */ 3880.838f, -7.5277553f, 4157.415f,
    },
    {   /* [1456] */
        /* x, y, z */ 3525.7832f, 0.0f, 3512.3064f,
    },
    {   /* [1457] */
        /* x, y, z */ 3395.7532f, 0.0f, 3395.7666f,
    },
    {   /* [1458] */
        /* x, y, z */ 2884.487f, 0.0f, 2501.3958f,
    },
    {   /* [1459] */
        /* x, y, z */ 2885.9832f, 0.0f, 2505.7383f,
    },
    {   /* [1460] */
        /* x, y, z */ 2920.566f, 0.0f, 2542.6475f,
    },
    {   /* [1461] */
        /* x, y, z */ 2905.7388f, 0.0f, 2497.7683f,
    },
    {   /* [1462] */
        /* x, y, z */ 2811.3557f, 0.0f, 2521.7095f,
    },
    {   /* [1463] */
        /* x, y, z */ 2761.8008f, 0.0f, 2440.9102f,
    },
    {   /* [1464] */
        /* x, y, z */ 2759.5522f, 0.0f, 2434.5552f,
    },
    {   /* [1465] */
        /* x, y, z */ 2509.8313f, 0.0f, 2012.3042f,
    },
    {   /* [1466] */
        /* x, y, z */ 2417.227f, 0.0f, 861.94867f,
    },
    {   /* [1467] */
        /* x, y, z */ 2412.6897f, 0.0f, 861.67725f,
    },
    {   /* [1468] */
        /* x, y, z */ 2418.6501f, 0.0f, 862.091f,
    },
    {   /* [1469] */
        /* x, y, z */ 2419.3733f, 0.0f, 851.3864f,
    },
    {   /* [1470] */
        /* x, y, z */ 2414.8103f, 0.0f, 851.20526f,
    },
    {   /* [1471] */
        /* x, y, z */ 1191.714f, 0.0f, 543.95764f,
    },
    {   /* [1472] */
        /* x, y, z */ 1190.4146f, 0.0f, 546.79486f,
    },
    {   /* [1473] */
        /* x, y, z */ 440.81085f, 0.0f, 331.38492f,
    },
    {   /* [1474] */
        /* x, y, z */ 506.44284f, 0.0f, 302.1893f,
    },
    {   /* [1475] */
        /* x, y, z */ 493.11432f, 0.0f, 301.48795f,
    },
    {   /* [1476] */
        /* x, y, z */ 521.29016f, 0.0f, 331.6271f,
    },
    {   /* [1477] */
        /* x, y, z */ 507.87848f, 0.0f, 331.58673f,
    },
    {   /* [1478] */
        /* x, y, z */ 493.94196f, 0.0f, 331.5448f,
    },
    {   /* [1479] */
        /* x, y, z */ 448.21286f, 0.0f, 356.8804f,
    },
    {   /* [1480] */
        /* x, y, z */ 446.54764f, 0.0f, 331.4022f,
    },
    {   /* [1481] */
        /* x, y, z */ 453.72125f, 0.0f, 356.85538f,
    },
    {   /* [1482] */
        /* x, y, z */ 451.77698f, 0.0f, 331.41794f,
    },
    {   /* [1483] */
        /* x, y, z */ 1080.1539f, 0.0f, 492.91223f,
    },
    {   /* [1484] */
        /* x, y, z */ 639.8522f, -0.85f, 236.20259f,
    },
};

int vertexIds0[] = { 551, 548, 1484, 490, 491 };
int vertexIds1[] = { 487, 489, 490, 1484 };
int vertexIds2[] = { 570, 1483, 519, 520, 573 };
int vertexIds3[] = { 572, 1483, 570, 569 };
int vertexIds4[] = { 572, 516, 519, 1483 };
int vertexIds5[] = { 1306, 1475, 1478, 1482, 1482, 1480, 1473 };
int vertexIds6[] = { 80, 1306, 1473, 1473, 1307, 1300 };
int vertexIds7[] = { 1481, 1482, 1478, 1477, 1476, 113, 1301 };
int vertexIds8[] = { 1479, 1480, 1482, 1481 };
int vertexIds9[] = { 1303, 1300, 1307, 1479, 1481, 1481, 1301, 1302 };
int vertexIds10[] = { 1473, 1480, 1479, 1307 };
int vertexIds11[] = { 1475, 1474, 1477, 1478 };
int vertexIds12[] = { 1474, 469, 1476, 1477 };
int vertexIds13[] = { 1476, 469, 473, 470, 114, 113 };
int vertexIds14[] = { 520, 127, 522, 521, 524, 1471, 1472, 531 };
int vertexIds15[] = { 577, 523, 574, 531, 1472, 693 };
int vertexIds16[] = { 578, 1471, 524, 526, 525, 579 };
int vertexIds17[] = { 578, 693, 1472, 1471 };
int vertexIds18[] = { 1469, 1468, 1466, 1467, 837, 1470 };
int vertexIds19[] = { 621, 1469, 1470, 623 };
int vertexIds20[] = { 838, 614, 623, 1470, 837 };
int vertexIds21[] = { 692, 1468, 1469, 839 };
int vertexIds22[] = { 620, 1466, 1468, 692, 617 };
int vertexIds23[] = { 618, 839, 1469, 621 };
int vertexIds24[] = { 624, 1467, 1466, 620 };
int vertexIds25[] = { 240, 616, 838, 837, 1467, 1467, 624 };
int vertexIds26[] = { 900, 898, 1465, 903 };
int vertexIds27[] = { 880, 904, 1465, 898, 881 };
int vertexIds28[] = { 906, 905, 903, 1465, 904 };
int vertexIds29[] = { 1378, 1463, 694, 697 };
int vertexIds30[] = { 962, 661, 1382, 1464 };
int vertexIds31[] = { 1378, 962, 1464, 1463 };
int vertexIds32[] = { 1369, 1263, 1462, 1365 };
int vertexIds33[] = { 1371, 1370, 1462, 1462, 1375 };
int vertexIds34[] = { 1375, 1462, 1263, 1264 };
int vertexIds35[] = { 1258, 1259, 1461, 1459, 1458 };
int vertexIds36[] = { 1259, 802, 803, 1461 };
int vertexIds37[] = { 1356, 1142, 1460, 1355 };
int vertexIds38[] = { 1141, 1357, 1355, 1460, 1140 };
int vertexIds39[] = { 701, 706, 1140, 1460, 1142 };
int vertexIds40[] = { 803, 279, 707, 700, 1459, 1461 };
int vertexIds41[] = { 698, 275, 277, 1458, 1459, 700 };
int vertexIds42[] = { 699, 1260, 1261, 802, 1259, 1258, 1184 };
int vertexIds43[] = { 1258, 1458, 277, 278, 1184 };
int vertexIds44[] = { 1342, 1457, 1340, 1343 };
int vertexIds45[] = { 1457, 710, 1088, 1340 };
int vertexIds46[] = { 1456, 1332, 1084, 1337, 1336 };
int vertexIds47[] = { 1332, 1456, 310, 714 };
int vertexIds48[] = { 798, 1335, 1332, 714 };
int vertexIds49[] = { 1037, 1036, 1040, 1455, 1455, 1041 };
int vertexIds50[] = { 1041, 1455, 1027, 1025 };
int vertexIds51[] = { 1029, 1032, 1033, 1025, 1027 };
int vertexIds52[] = { 784, 785, 1313, 1453 };
int vertexIds53[] = { 1319, 1454, 1453, 1313 };
int vertexIds54[] = { 781, 1318, 1454, 1454, 1319, 782 };
int vertexIds55[] = { 1452, 1246, 1323, 1322, 1324, 1450 };
int vertexIds56[] = { 1323, 1246, 784, 339 };
int vertexIds57[] = { 1325, 1247, 1452, 1450 };
int vertexIds58[] = { 1182, 1183, 1245, 1451, 342 };
int vertexIds59[] = { 722, 342, 1451, 1451, 1247, 1325, 723 };
int vertexIds60[] = { 1183, 724, 786, 785, 1245 };
int vertexIds61[] = { 1203, 1204, 1325, 1450, 1450, 1324 };
int vertexIds62[] = { 1028, 1029, 1039, 1035, 1030, 1448, 1448, 1024 };
int vertexIds63[] = { 1449, 431, 1024, 1448 };
int vertexIds64[] = { 741, 1449, 1448, 1030, 1023 };
int vertexIds65[] = { 737, 382, 431, 1449, 1449, 741 };
int vertexIds66[] = { 51, 53, 1007, 1005, 999, 1308, 52, 9 };
int vertexIds67[] = { 1009, 1001, 1003, 999, 1005 };
int vertexIds68[] = { 1007, 1011, 1009, 1005 };
int vertexIds69[] = { 1000, 1001, 1009, 1008 };
int vertexIds70[] = { 1018, 1446, 1444, 351 };
int vertexIds71[] = { 52, 748, 1447, 1446 };
int vertexIds72[] = { 1444, 1446, 1447, 1445 };
int vertexIds73[] = { 52, 1446, 1018, 9 };
int vertexIds74[] = { 199, 351, 1444, 1445, 746, 745 };
int vertexIds75[] = { 39, 41, 993, 992, 991 };
int vertexIds76[] = { 41, 11, 994, 993 };
int vertexIds77[] = { 990, 1440, 1441, 39, 991, 986 };
int vertexIds78[] = { 1440, 1198, 1197, 1441 };
int vertexIds79[] = { 1443, 11, 41, 1442 };
int vertexIds80[] = { 1200, 1199, 1443, 1442 };
int vertexIds81[] = { 1441, 1197, 1200, 1442 };
int vertexIds82[] = { 41, 39, 1441, 1442 };
int vertexIds83[] = { 1197, 1198, 1196, 1195 };
int vertexIds84[] = { 832, 1436, 101, 542 };
int vertexIds85[] = { 584, 1439, 542, 482 };
int vertexIds86[] = { 541, 1439, 584, 474 };
int vertexIds87[] = { 1436, 832, 1299, 104 };
int vertexIds88[] = { 1438, 471, 534, 472, 1299, 832 };
int vertexIds89[] = { 539, 102, 471, 1438, 1437, 541, 540 };
int vertexIds90[] = { 832, 542, 1439, 541, 1437 };
int vertexIds91[] = { 98, 101, 1436, 104, 103 };
int vertexIds92[] = { 539, 540, 100, 73, 72 };
int vertexIds93[] = { 543, 1435, 975, 482 };
int vertexIds94[] = { 1433, 1434, 1298, 975, 1435 };
int vertexIds95[] = { 1434, 1433, 1432, 476, 478, 479 };
int vertexIds96[] = { 479, 480, 868, 976, 974, 1434 };
int vertexIds97[] = { 76, 476, 1432, 477, 77 };
int vertexIds98[] = { 1432, 1433, 1435, 543, 475, 477 };
int vertexIds99[] = { 1430, 1429, 501, 504 };
int vertexIds100[] = { 69, 501, 1429 };
int vertexIds101[] = { 499, 68, 69, 1429 };
int vertexIds102[] = { 1431, 1430, 504, 557, 500 };
int vertexIds103[] = { 498, 1431, 500, 556, 555 };
int vertexIds104[] = { 93, 97, 555, 556 };
int vertexIds105[] = { 1177, 1426, 1426, 513, 511, 91, 1178 };
int vertexIds106[] = { 561, 1427, 1428, 510 };
int vertexIds107[] = { 1427, 1175, 1176, 1428 };
int vertexIds108[] = { 513, 1426, 1427, 561 };
int vertexIds109[] = { 1426, 1177, 1175, 1427 };
int vertexIds110[] = { 91, 511, 89, 90 };
int vertexIds111[] = { 1424, 951, 950, 1423 };
int vertexIds112[] = { 563, 131, 1424, 1423 };
int vertexIds113[] = { 950, 949, 1425, 1423 };
int vertexIds114[] = { 1425, 514, 563, 1423 };
int vertexIds115[] = { 130, 514, 1425, 1425, 949, 952 };
int vertexIds116[] = { 1422, 1421, 137, 203, 822 };
int vertexIds117[] = { 1422, 822, 134, 517 };
int vertexIds118[] = { 514, 130, 137, 1421, 1421, 518 };
int vertexIds119[] = { 912, 1274, 1414, 1413 };
int vertexIds120[] = { 1277, 912, 1413, 1412 };
int vertexIds121[] = { 1411, 1276, 1277, 1412 };
int vertexIds122[] = { 1412, 1417, 1416, 1411 };
int vertexIds123[] = { 1416, 1417, 921, 922 };
int vertexIds124[] = { 1410, 1411, 1416, 1418 };
int vertexIds125[] = { 1418, 1416, 922, 914 };
int vertexIds126[] = { 1413, 1419, 1417, 1412 };
int vertexIds127[] = { 1417, 1419, 920, 921 };
int vertexIds128[] = { 1413, 1414, 1420, 1419 };
int vertexIds129[] = { 1419, 1420, 915, 920 };
int vertexIds130[] = { 468, 606, 917, 915, 1420, 1420, 1414, 1415 };
int vertexIds131[] = { 1272, 1276, 1411, 1410, 909 };
int vertexIds132[] = { 1415, 1414, 1274, 913 };
int vertexIds133[] = { 608, 467, 916, 919 };
int vertexIds134[] = { 607, 608, 919, 918 };
int vertexIds135[] = { 1406, 1407, 612, 235 };
int vertexIds136[] = { 1230, 1231, 1407, 1406 };
int vertexIds137[] = { 1409, 610, 611, 1408 };
int vertexIds138[] = { 1232, 1233, 1409, 1408 };
int vertexIds139[] = { 612, 1407, 1408, 611 };
int vertexIds140[] = { 1407, 1231, 1232, 1408 };
int vertexIds141[] = { 234, 610, 1409, 1409, 1233, 1234 };
int vertexIds142[] = { 612, 1403, 1402, 235 };
int vertexIds143[] = { 1405, 1404, 611, 610 };
int vertexIds144[] = { 611, 1404, 1403, 612 };
int vertexIds145[] = { 234, 282, 1185, 613, 1405, 610 };
int vertexIds146[] = { 1399, 1400, 1218, 1217 };
int vertexIds147[] = { 1220, 1221, 1400, 1399 };
int vertexIds148[] = { 1218, 1400, 1221, 1222, 631 };
int vertexIds149[] = { 1401, 1223, 1220, 1399 };
int vertexIds150[] = { 1219, 1401, 1399, 1217 };
int vertexIds151[] = { 1213, 1153, 1394, 1155, 1396, 1396, 1212 };
int vertexIds152[] = { 1397, 1396, 1155, 1151 };
int vertexIds153[] = { 1212, 1396, 1397, 1211 };
int vertexIds154[] = { 1397, 1398, 1214, 1211 };
int vertexIds155[] = { 1152, 1398, 1397, 1151 };
int vertexIds156[] = { 362, 1386, 648, 835, 1389, 1395, 1395, 642 };
int vertexIds157[] = { 1395, 1393, 805, 642 };
int vertexIds158[] = { 1389, 1154, 1393, 1395 };
int vertexIds159[] = { 1154, 1155, 1394, 1393 };
int vertexIds160[] = { 1393, 1394, 1153, 805 };
int vertexIds161[] = { 833, 1390, 1389, 835 };
int vertexIds162[] = { 1391, 1390, 833, 834 };
int vertexIds163[] = { 836, 1392, 1391, 834 };
int vertexIds164[] = { 1148, 1388, 1387, 363 };
int vertexIds165[] = { 883, 884, 1387, 1388, 892 };
int vertexIds166[] = { 1150, 1386, 362, 887, 888 };
int vertexIds167[] = { 891, 899, 1150, 888 };
int vertexIds168[] = { 649, 1385, 366 };
int vertexIds169[] = { 412, 1385, 649, 688, 689, 367 };
int vertexIds170[] = { 690, 121, 1383, 1384, 1384, 412, 691 };
int vertexIds171[] = { 643, 1385, 412, 1384, 1384, 1383, 121 };
int vertexIds172[] = { 659, 260, 660, 1382, 661 };
int vertexIds173[] = { 291, 1377, 1463, 1464 };
int vertexIds174[] = { 1262, 873, 694, 1463, 1377 };
int vertexIds175[] = { 1464, 1382, 660, 290, 291 };
int vertexIds176[] = { 696, 695, 1379, 1380 };
int vertexIds177[] = { 1378, 697, 696, 1380 };
int vertexIds178[] = { 695, 665, 1381, 1379 };
int vertexIds179[] = { 1143, 1376, 1375, 1264, 708 };
int vertexIds180[] = { 1376, 1374, 1373, 1372, 1371, 1375 };
int vertexIds181[] = { 1262, 1370, 1371, 871, 873 };
int vertexIds182[] = { 1372, 869, 871, 1371 };
int vertexIds183[] = { 870, 869, 1372, 1373 };
int vertexIds184[] = { 1374, 872, 870, 1373 };
int vertexIds185[] = { 1366, 1362, 1363, 1367 };
int vertexIds186[] = { 1363, 1364, 1368, 1367 };
int vertexIds187[] = { 1359, 1358, 1356, 1355 };
int vertexIds188[] = { 1357, 1360, 1359, 1355 };
int vertexIds189[] = { 1361, 147, 701, 1142, 1356, 1358 };
int vertexIds190[] = { 1016, 1352, 1353, 1115 };
int vertexIds191[] = { 1353, 1352, 1017, 1114 };
int vertexIds192[] = { 1354, 1353, 1114, 1055 };
int vertexIds193[] = { 1115, 1353, 1354, 1068 };
int vertexIds194[] = { 1078, 1054, 1017, 1352, 1352, 1016 };
int vertexIds195[] = { 1350, 1095, 1097, 1349 };
int vertexIds196[] = { 1346, 1347, 1350, 1349 };
int vertexIds197[] = { 1351, 1096, 1095, 1350 };
int vertexIds198[] = { 1347, 1348, 1351, 1350 };
int vertexIds199[] = { 1098, 300, 709, 1346, 1349, 1349, 1097 };
int vertexIds200[] = { 740, 1347, 1346, 709 };
int vertexIds201[] = { 298, 1348, 1347, 740 };
int vertexIds202[] = { 1093, 709, 300, 1345 };
int vertexIds203[] = { 1342, 1093, 1345, 301 };
int vertexIds204[] = { 151, 710, 1457, 1342, 301 };
int vertexIds205[] = { 298, 1094, 1344, 1112, 1113 };
int vertexIds206[] = { 297, 296, 1113, 1112 };
int vertexIds207[] = { 1093, 1094, 298, 740, 709 };
int vertexIds208[] = { 302, 301, 1345, 300, 299 };
int vertexIds209[] = { 1340, 1341, 1344, 1343 };
int vertexIds210[] = { 1088, 152, 1341, 1340 };
int vertexIds211[] = { 801, 314, 1339, 316 };
int vertexIds212[] = { 1250, 1086, 1085, 1339, 314 };
int vertexIds213[] = { 1337, 1338, 315, 1336 };
int vertexIds214[] = { 1084, 1331, 1338, 1337 };
int vertexIds215[] = { 1251, 313, 315, 1338 };
int vertexIds216[] = { 1335, 1087, 1084, 1332 };
int vertexIds217[] = { 313, 305, 303, 315 };
int vertexIds218[] = { 1333, 1085, 1086, 1334 };
int vertexIds219[] = { 309, 1333, 1334, 797 };
int vertexIds220[] = { 1334, 1335, 798, 797 };
int vertexIds221[] = { 1086, 1087, 1335, 1334 };
int vertexIds222[] = { 711, 1251, 1338, 1331 };
int vertexIds223[] = { 799, 325, 792, 719, 800 };
int vertexIds224[] = { 322, 720, 800, 1330 };
int vertexIds225[] = { 719, 321, 1330, 800 };
int vertexIds226[] = { 321, 320, 319, 322, 1330 };
int vertexIds227[] = { 1327, 720, 322, 1326 };
int vertexIds228[] = { 416, 721, 1083, 1327, 1326 };
int vertexIds229[] = { 326, 790, 1328, 1329 };
int vertexIds230[] = { 790, 720, 1327, 1328 };
int vertexIds231[] = { 1204, 1248, 1208, 124, 125 };
int vertexIds232[] = { 340, 341, 1182, 342, 343 };
int vertexIds233[] = { 1322, 1323, 330, 329, 1202, 1201 };
int vertexIds234[] = { 1201, 1203, 1324, 1322 };
int vertexIds235[] = { 1316, 339, 784, 1453 };
int vertexIds236[] = { 786, 1315, 1313, 785 };
int vertexIds237[] = { 341, 338, 725, 1317, 1317, 1314, 724 };
int vertexIds238[] = { 1317, 1320, 1315, 1314 };
int vertexIds239[] = { 725, 783, 1320, 1317 };
int vertexIds240[] = { 1316, 1453, 1454, 1318, 1321 };
int vertexIds241[] = { 337, 1321, 1318, 781 };
int vertexIds242[] = { 1320, 783, 782, 1319 };
int vertexIds243[] = { 1315, 1320, 1319, 1313 };
int vertexIds244[] = { 1315, 786, 724, 1314 };
int vertexIds245[] = { 748, 52, 1308, 1309 };
int vertexIds246[] = { 1308, 999, 1003, 1309 };
int vertexIds247[] = { 1003, 1001, 1310, 1309 };
int vertexIds248[] = { 1310, 1002, 748, 1309 };
int vertexIds249[] = { 1311, 747, 1002, 1310 };
int vertexIds250[] = { 1001, 1000, 1311, 1310 };
int vertexIds251[] = { 998, 1312, 1311, 1000 };
int vertexIds252[] = { 1312, 8, 747, 1311 };
int vertexIds253[] = { 1304, 82, 81, 1305 };
int vertexIds254[] = { 1303, 1302, 1304, 1305 };
int vertexIds255[] = { 975, 1298, 474, 584, 482 };
int vertexIds256[] = { 79, 829, 830, 866, 865, 110 };
int vertexIds257[] = { 502, 497, 499, 1429, 1430 };
int vertexIds258[] = { 1176, 1174, 281, 562, 1297 };
int vertexIds259[] = { 562, 209, 208, 1297 };
int vertexIds260[] = { 955, 953, 1296, 1295 };
int vertexIds261[] = { 1177, 1178, 1295, 1296, 1173 };
int vertexIds262[] = { 1172, 213, 212, 952, 1294 };
int vertexIds263[] = { 949, 1167, 1294, 952 };
int vertexIds264[] = { 1167, 1169, 1172, 1294 };
int vertexIds265[] = { 1292, 211, 210, 1293 };
int vertexIds266[] = { 1168, 1292, 1293, 1171 };
int vertexIds267[] = { 576, 577, 580 };
int vertexIds268[] = { 1291, 947, 1164, 943, 1290 };
int vertexIds269[] = { 1290, 219, 218, 1291 };
int vertexIds270[] = { 942, 1165, 1289, 944 };
int vertexIds271[] = { 945, 948, 1289, 1165 };
int vertexIds272[] = { 948, 216, 217, 944, 1289, 1289 };
int vertexIds273[] = { 605, 1288, 938, 590, 588 };
int vertexIds274[] = { 1288, 605, 223, 222 };
int vertexIds275[] = { 1286, 1287, 931, 1162, 812 };
int vertexIds276[] = { 1287, 1286, 227, 226 };
int vertexIds277[] = { 810, 1163, 1285, 813 };
int vertexIds278[] = { 1163, 932, 933, 1285 };
int vertexIds279[] = { 933, 224, 225, 813, 1285, 1285 };
int vertexIds280[] = { 1283, 1284, 929, 1157, 924 };
int vertexIds281[] = { 1284, 1283, 231, 230 };
int vertexIds282[] = { 925, 1156, 1282, 926 };
int vertexIds283[] = { 927, 593, 1282, 1156 };
int vertexIds284[] = { 593, 229, 228, 926, 1282, 1282 };
int vertexIds285[] = { 614, 838, 616, 635, 1281 };
int vertexIds286[] = { 1281, 635, 394, 395 };
int vertexIds287[] = { 618, 621, 622, 619 };
int vertexIds288[] = { 285, 245, 619, 1278 };
int vertexIds289[] = { 1186, 285, 1278, 1280, 1279 };
int vertexIds290[] = { 1275, 1276, 1272, 910 };
int vertexIds291[] = { 1275, 639, 1277, 1276 };
int vertexIds292[] = { 1275, 910, 639 };
int vertexIds293[] = { 272, 465, 639, 910 };
int vertexIds294[] = { 1274, 912, 640, 1273 };
int vertexIds295[] = { 1273, 640, 641, 911 };
int vertexIds296[] = { 913, 1274, 1273, 911 };
int vertexIds297[] = { 466, 641, 640, 594 };
int vertexIds298[] = { 1238, 1239, 1271, 1242 };
int vertexIds299[] = { 1234, 1233, 1242, 1271 };
int vertexIds300[] = { 1234, 1271, 1271, 1239, 1240, 252, 253 };
int vertexIds301[] = { 1270, 634, 630, 1225, 1223 };
int vertexIds302[] = { 634, 1270, 391, 390 };
int vertexIds303[] = { 1222, 1221, 1224, 1269 };
int vertexIds304[] = { 1227, 1228, 1269, 1224 };
int vertexIds305[] = { 1213, 1212, 1215, 1268 };
int vertexIds306[] = { 1268, 1215, 1218, 631 };
int vertexIds307[] = { 631, 392, 393, 1213, 1268 };
int vertexIds308[] = { 400, 402, 1267, 1266 };
int vertexIds309[] = { 690, 691, 1265, 413 };
int vertexIds310[] = { 1381, 1144, 962, 1378, 1380, 1379 };
int vertexIds311[] = { 1369, 1366, 1264, 1263 };
int vertexIds312[] = { 1367, 1368, 293, 708 };
int vertexIds313[] = { 708, 293, 276, 1143 };
int vertexIds314[] = { 1261, 1260, 1361, 1358 };
int vertexIds315[] = { 181, 182, 262, 263 };
int vertexIds316[] = { 1137, 1133, 1135, 1139 };
int vertexIds317[] = { 149, 1135, 1133, 703 };
int vertexIds318[] = { 1256, 1111, 1110, 1132, 1257 };
int vertexIds319[] = { 1122, 1123, 1256, 1257 };
int vertexIds320[] = { 1254, 1255, 1015, 1126 };
int vertexIds321[] = { 1053, 1075, 1116, 1014, 1015 };
int vertexIds322[] = { 1016, 1255, 1254, 1078 };
int vertexIds323[] = { 1126, 1076, 1077, 1078, 1254 };
int vertexIds324[] = { 1097, 1103, 1252, 1253, 1090, 1098 };
int vertexIds325[] = { 1101, 1102, 1253, 1252 };
int vertexIds326[] = { 151, 313, 1251, 711, 710 };
int vertexIds327[] = { 325, 799, 326, 1249, 791 };
int vertexIds328[] = { 1249, 324, 323, 791 };
int vertexIds329[] = { 1210, 1248, 1204, 1203 };
int vertexIds330[] = { 1207, 1208, 1248, 1210 };
int vertexIds331[] = { 1451, 1245, 1246, 1452, 1247 };
int vertexIds332[] = { 1245, 785, 784, 1246 };
int vertexIds333[] = { 17, 15, 7, 6 };
int vertexIds334[] = { 1043, 16, 1244, 17, 1044 };
int vertexIds335[] = { 15, 17, 1244, 49, 48 };
int vertexIds336[] = { 50, 45, 49, 1244, 16 };
int vertexIds337[] = { 1195, 1196, 1243, 1192 };
int vertexIds338[] = { 1243, 1190, 1189, 1192 };
int vertexIds339[] = { 22, 23, 24, 1190, 1243 };
int vertexIds340[] = { 28, 24, 23, 27 };
int vertexIds341[] = { 1241, 1242, 1233, 1232, 1231, 1230 };
int vertexIds342[] = { 1235, 1236, 1237, 1238, 1242, 1241 };
int vertexIds343[] = { 467, 608, 1236, 1235 };
int vertexIds344[] = { 607, 606, 1238, 1237 };
int vertexIds345[] = { 1236, 608, 607, 1237 };
int vertexIds346[] = { 606, 468, 609, 1239, 1238 };
int vertexIds347[] = { 609, 1240, 1239 };
int vertexIds348[] = { 1225, 630, 1229, 1226, 1227, 1224 };
int vertexIds349[] = { 633, 629, 1227, 1226 };
int vertexIds350[] = { 1227, 629, 248, 1228 };
int vertexIds351[] = { 1229, 249, 633, 1226 };
int vertexIds352[] = { 1224, 1221, 1220, 1223, 1225 };
int vertexIds353[] = { 1216, 1219, 1217, 1218, 1215 };
int vertexIds354[] = { 1214, 1216, 1215, 1212, 1211 };
int vertexIds355[] = { 1210, 1203, 1201, 1202, 1209 };
int vertexIds356[] = { 1209, 1206, 1205, 1207, 1210 };
int vertexIds357[] = { 1206, 417, 787, 1205 };
int vertexIds358[] = { 721, 1207, 1205, 787 };
int vertexIds359[] = { 1207, 721, 416, 1208 };
int vertexIds360[] = { 1199, 1200, 1197, 1200 };
int vertexIds361[] = { 1193, 1199, 1200, 1194 };
int vertexIds362[] = { 1200, 1197, 1195, 1194 };
int vertexIds363[] = { 1191, 1193, 1194, 1195, 1192 };
int vertexIds364[] = { 1187, 1191, 1192, 1189, 1188 };
int vertexIds365[] = { 29, 1187, 1188, 995 };
int vertexIds366[] = { 1188, 1189, 40, 995 };
int vertexIds367[] = { 1189, 1190, 30, 40 };
int vertexIds368[] = { 282, 283, 1186, 1279, 1185 };
int vertexIds369[] = { 1279, 1280, 637, 613, 1185 };
int vertexIds370[] = { 232, 285, 1186, 283, 233 };
int vertexIds371[] = { 415, 699, 1184, 278, 414 };
int vertexIds372[] = { 724, 1183, 1182, 341 };
int vertexIds373[] = { 474, 1298, 973, 972, 481 };
int vertexIds374[] = { 1434, 974, 973, 1298 };
int vertexIds375[] = { 1431, 498, 496, 554, 502, 1430 };
int vertexIds376[] = { 1179, 512, 508, 1180 };
int vertexIds377[] = { 511, 513, 1179, 1180 };
int vertexIds378[] = { 1179, 513, 561, 510, 1181 };
int vertexIds379[] = { 1181, 509, 583, 512, 1179 };
int vertexIds380[] = { 509, 1181, 1181, 510, 560, 559 };
int vertexIds381[] = { 559, 560, 86, 84 };
int vertexIds382[] = { 1177, 1173, 1174, 1176, 1175 };
int vertexIds383[] = { 1174, 1173, 953, 954, 281 };
int vertexIds384[] = { 1169, 1167, 1168, 1171, 1170 };
int vertexIds385[] = { 956, 1169, 1170, 957 };
int vertexIds386[] = { 1170, 1171, 958, 957 };
int vertexIds387[] = { 951, 1168, 1167, 949, 950 };
int vertexIds388[] = { 945, 1165, 1166, 947, 946 };
int vertexIds389[] = { 943, 1166, 1165, 942, 941 };
int vertexIds390[] = { 1163, 810, 811, 812, 1162 };
int vertexIds391[] = { 932, 1163, 1162, 931, 930 };
int vertexIds392[] = { 810, 1159, 1158, 811 };
int vertexIds393[] = { 1158, 1159, 845, 846 };
int vertexIds394[] = { 1160, 1158, 846, 847 };
int vertexIds395[] = { 811, 1158, 1160, 812 };
int vertexIds396[] = { 845, 1159, 1161, 848 };
int vertexIds397[] = { 1159, 810, 813, 1161 };
int vertexIds398[] = { 808, 924, 923, 807 };
int vertexIds399[] = { 1157, 929, 928, 927, 1156 };
int vertexIds400[] = { 1156, 925, 923, 924, 1157 };
int vertexIds401[] = { 912, 1277, 639, 638, 640 };
int vertexIds402[] = { 840, 241, 617, 692, 839 };
int vertexIds403[] = { 287, 1152, 1151, 1155, 1154, 804 };
int vertexIds404[] = { 648, 1386, 1150, 1149 };
int vertexIds405[] = { 1148, 363, 646, 647, 648, 1149 };
int vertexIds406[] = { 1148, 1149, 1147, 1145, 1146 };
int vertexIds407[] = { 835, 648, 647, 833 };
int vertexIds408[] = { 1147, 1149, 1150, 899 };
int vertexIds409[] = { 895, 897, 899, 891 };
int vertexIds410[] = { 1148, 1146, 892, 1388 };
int vertexIds411[] = { 896, 892, 1146, 959 };
int vertexIds412[] = { 646, 363, 402, 400, 836, 834 };
int vertexIds413[] = { 1145, 1147, 961, 960 };
int vertexIds414[] = { 961, 1147, 899, 897 };
int vertexIds415[] = { 897, 900, 903, 961 };
int vertexIds416[] = { 1145, 960, 959, 1146 };
int vertexIds417[] = { 907, 901, 896, 959 };
int vertexIds418[] = { 903, 905, 960, 961 };
int vertexIds419[] = { 292, 289, 662, 1144, 1381 };
int vertexIds420[] = { 1366, 1367, 708, 1264 };
int vertexIds421[] = { 706, 148, 295, 294, 1141, 1140 };
int vertexIds422[] = { 1137, 1122, 1124, 1136 };
int vertexIds423[] = { 1134, 1133, 1137, 1136, 1138 };
int vertexIds424[] = { 1138, 1136, 1124, 1121 };
int vertexIds425[] = { 1137, 1139, 1123, 1122 };
int vertexIds426[] = { 150, 704, 703, 1133, 1134 };
int vertexIds427[] = { 149, 264, 265, 1139, 1135 };
int vertexIds428[] = { 1130, 1129, 1061, 1062 };
int vertexIds429[] = { 1121, 1131, 1063, 1129, 1130 };
int vertexIds430[] = { 1131, 1132, 1110, 1120, 1063 };
int vertexIds431[] = { 1132, 1131, 1121, 1124, 1122 };
int vertexIds432[] = { 1127, 1128, 1074, 1105, 1106, 1075 };
int vertexIds433[] = { 1127, 1073, 1072, 1128 };
int vertexIds434[] = { 1117, 1107, 1014, 1116 };
int vertexIds435[] = { 1067, 1126, 1015, 1014 };
int vertexIds436[] = { 1125, 1255, 1016, 1115, 1068 };
int vertexIds437[] = { 1015, 1255, 1125, 1053 };
int vertexIds438[] = { 702, 703, 704, 705 };
int vertexIds439[] = { 1063, 1120, 1119, 1051 };
int vertexIds440[] = { 1120, 1110, 1109, 1119 };
int vertexIds441[] = { 1119, 1118, 1105, 1074, 1051 };
int vertexIds442[] = { 1117, 1118, 1108, 1107 };
int vertexIds443[] = { 1109, 1108, 1118, 1119 };
int vertexIds444[] = { 1105, 1118, 1117, 1106 };
int vertexIds445[] = { 1075, 1106, 1117, 1116 };
int vertexIds446[] = { 1057, 1055, 1114, 1092 };
int vertexIds447[] = { 1091, 1092, 1114, 1017 };
int vertexIds448[] = { 1099, 1100, 1057, 1092 };
int vertexIds449[] = { 1110, 1111, 1050, 1109 };
int vertexIds450[] = { 1050, 1066, 1108, 1109 };
int vertexIds451[] = { 374, 149, 703, 702 };
int vertexIds452[] = { 1108, 1066, 1052, 1107 };
int vertexIds453[] = { 1107, 1052, 1067, 1014 };
int vertexIds454[] = { 1091, 1017, 1054, 1056 };
int vertexIds455[] = { 1102, 1101, 1091, 1056 };
int vertexIds456[] = { 1104, 1100, 1099, 1101, 1103 };
int vertexIds457[] = { 1103, 1097, 1095, 1096, 1104 };
int vertexIds458[] = { 1065, 1064, 1100, 1104, 1104, 1096 };
int vertexIds459[] = { 1091, 1101, 1099, 1092 };
int vertexIds460[] = { 1093, 1342, 1343, 1344, 1094 };
int vertexIds461[] = { 1079, 1064, 1065, 1080 };
int vertexIds462[] = { 1089, 311, 152, 1088 };
int vertexIds463[] = { 710, 711, 1089, 1088 };
int vertexIds464[] = { 1059, 1060, 1079, 1080 };
int vertexIds465[] = { 1047, 1046, 1045, 1049, 1048 };
int vertexIds466[] = { 1071, 1070, 1072, 1073 };
int vertexIds467[] = { 1062, 1061, 1058, 1069 };
int vertexIds468[] = { 307, 309, 797, 798, 796 };
int vertexIds469[] = { 796, 798, 714, 715 };
int vertexIds470[] = { 795, 796, 715, 716 };
int vertexIds471[] = { 1081, 787, 417, 1082 };
int vertexIds472[] = { 1329, 1328, 1081, 1082 };
int vertexIds473[] = { 1083, 1081, 1328, 1327 };
int vertexIds474[] = { 721, 787, 1081, 1083 };
int vertexIds475[] = { 0, 1043, 1044, 1 };
int vertexIds476[] = { 1040, 1036, 1035, 1039 };
int vertexIds477[] = { 1029, 1027, 1455, 1040, 1039 };
int vertexIds478[] = { 1041, 1025, 1026, 1042 };
int vertexIds479[] = { 1037, 1041, 1042, 1038 };
int vertexIds480[] = { 1036, 1023, 1030, 1035 };
int vertexIds481[] = { 1022, 1021, 1037, 1038 };
int vertexIds482[] = { 1037, 1021, 1023, 1036 };
int vertexIds483[] = { 1032, 1029, 1028, 1031 };
int vertexIds484[] = { 432, 742, 1032, 1031 };
int vertexIds485[] = { 1033, 753, 434, 1034 };
int vertexIds486[] = { 1026, 1025, 1033, 1034 };
int vertexIds487[] = { 1032, 742, 753, 1033 };
int vertexIds488[] = { 741, 1023, 1021, 1022, 430, 754 };
int vertexIds489[] = { 1019, 1447, 748, 1002, 747 };
int vertexIds490[] = { 1019, 348, 749, 746, 1445, 1447 };
int vertexIds491[] = { 747, 8, 1020, 1019 };
int vertexIds492[] = { 348, 1019, 1020 };
int vertexIds493[] = { 350, 349, 348, 1020, 8 };
int vertexIds494[] = { 351, 352, 353, 9, 1018 };
int vertexIds495[] = { 446, 445, 441, 447 };
int vertexIds496[] = { 445, 446, 443 };
int vertexIds497[] = { 344, 346, 353, 352 };
int vertexIds498[] = { 1013, 1011, 1007, 53 };
int vertexIds499[] = { 1013, 1012, 1010, 1011 };
int vertexIds500[] = { 43, 50, 1012, 1013, 1013, 53, 54, 44 };
int vertexIds501[] = { 1008, 1009, 1011, 1010 };
int vertexIds502[] = { 1012, 50, 1006, 1010 };
int vertexIds503[] = { 1008, 1010, 1006, 1004 };
int vertexIds504[] = { 998, 1000, 1008, 1004 };
int vertexIds505[] = { 29, 995, 996, 31 };
int vertexIds506[] = { 37, 38, 997, 996 };
int vertexIds507[] = { 997, 10, 31, 996 };
int vertexIds508[] = { 996, 995, 40, 37 };
int vertexIds509[] = { 986, 991, 992, 987 };
int vertexIds510[] = { 988, 993, 994, 989 };
int vertexIds511[] = { 987, 992, 993, 988 };
int vertexIds512[] = { 829, 78, 544, 830 };
int vertexIds513[] = { 830, 544, 486, 831 };
int vertexIds514[] = { 866, 830, 831, 984, 985 };
int vertexIds515[] = { 485, 486, 544, 488 };
int vertexIds516[] = { 984, 831, 108, 107, 971, 969, 965, 867 };
int vertexIds517[] = { 984, 867, 967, 863, 985 };
int vertexIds518[] = { 865, 866, 985, 985, 863, 862 };
int vertexIds519[] = { 966, 977, 978, 963 };
int vertexIds520[] = { 977, 967, 867, 978 };
int vertexIds521[] = { 964, 979, 980, 968 };
int vertexIds522[] = { 979, 965, 969, 980 };
int vertexIds523[] = { 980, 981, 970, 968 };
int vertexIds524[] = { 969, 971, 981, 980 };
int vertexIds525[] = { 981, 971, 107, 982 };
int vertexIds526[] = { 970, 981, 982, 484 };
int vertexIds527[] = { 863, 967, 977, 983 };
int vertexIds528[] = { 983, 977, 966, 864 };
int vertexIds529[] = { 978, 979, 964, 963 };
int vertexIds530[] = { 867, 965, 979, 978 };
int vertexIds531[] = { 862, 863, 983, 983, 864, 483 };
int vertexIds532[] = { 974, 976, 966, 963, 964 };
int vertexIds533[] = { 976, 868, 864, 966 };
int vertexIds534[] = { 970, 972, 973, 968 };
int vertexIds535[] = { 973, 974, 964, 968 };
int vertexIds536[] = { 109, 111, 479, 478 };
int vertexIds537[] = { 481, 972, 970, 484 };
int vertexIds538[] = { 483, 864, 868, 480 };
int vertexIds539[] = { 916, 914, 922, 921, 919 };
int vertexIds540[] = { 919, 921, 920, 918 };
int vertexIds541[] = { 918, 920, 915, 917 };
int vertexIds542[] = { 905, 907, 959, 960 };
int vertexIds543[] = { 1144, 662, 667, 666, 661, 962 };
int vertexIds544[] = { 906, 908, 907, 905 };
int vertexIds545[] = { 957, 954, 953, 956 };
int vertexIds546[] = { 957, 958, 281, 954 };
int vertexIds547[] = { 1172, 1169, 956, 953, 955 };
int vertexIds548[] = { 946, 598, 595, 533, 945 };
int vertexIds549[] = { 947, 129, 598, 946 };
int vertexIds550[] = { 945, 533, 132, 948 };
int vertexIds551[] = { 819, 818, 941, 942 };
int vertexIds552[] = { 943, 941, 818, 820 };
int vertexIds553[] = { 942, 944, 821, 819 };
int vertexIds554[] = { 938, 140, 603, 937 };
int vertexIds555[] = { 937, 603, 587, 939 };
int vertexIds556[] = { 939, 587, 141, 589, 940 };
int vertexIds557[] = { 221, 936, 591, 940, 940, 589, 220 };
int vertexIds558[] = { 814, 815, 588, 934 };
int vertexIds559[] = { 935, 934, 588, 590, 592 };
int vertexIds560[] = { 935, 816, 814, 934 };
int vertexIds561[] = { 817, 816, 935, 936 };
int vertexIds562[] = { 592, 591, 936, 935 };
int vertexIds563[] = { 930, 931, 850, 849 };
int vertexIds564[] = { 932, 930, 849, 851 };
int vertexIds565[] = { 933, 932, 851, 852 };
int vertexIds566[] = { 927, 928, 846, 845 };
int vertexIds567[] = { 846, 928, 929, 847 };
int vertexIds568[] = { 848, 593, 927, 845 };
int vertexIds569[] = { 923, 925, 809, 807 };
int vertexIds570[] = { 842, 809, 925, 926, 844 };
int vertexIds571[] = { 604, 594, 640, 638 };
int vertexIds572[] = { 901, 907, 908, 893 };
int vertexIds573[] = { 879, 878, 893, 908, 908, 906 };
int vertexIds574[] = { 906, 904, 880, 879 };
int vertexIds575[] = { 121, 878, 879, 645 };
int vertexIds576[] = { 645, 879, 880, 644 };
int vertexIds577[] = { 900, 902, 894, 898 };
int vertexIds578[] = { 895, 902, 900, 897 };
int vertexIds579[] = { 898, 894, 882, 881 };
int vertexIds580[] = { 644, 880, 881, 643 };
int vertexIds581[] = { 888, 887, 890, 889 };
int vertexIds582[] = { 886, 885, 884, 883 };
int vertexIds583[] = { 881, 882, 144, 643 };
int vertexIds584[] = { 877, 874, 696, 697 };
int vertexIds585[] = { 875, 695, 696, 874 };
int vertexIds586[] = { 869, 870, 875, 874 };
int vertexIds587[] = { 871, 869, 874, 877, 873 };
int vertexIds588[] = { 870, 872, 876, 875 };
int vertexIds589[] = { 547, 857, 858, 487 };
int vertexIds590[] = { 859, 857, 547, 67 };
int vertexIds591[] = { 60, 860, 861, 488 };
int vertexIds592[] = { 861, 860, 66, 489 };
int vertexIds593[] = { 858, 861, 489, 487 };
int vertexIds594[] = { 854, 585, 601, 853 };
int vertexIds595[] = { 818, 819, 854, 853 };
int vertexIds596[] = { 853, 601, 138, 855 };
int vertexIds597[] = { 820, 818, 853, 855 };
int vertexIds598[] = { 856, 139, 585, 854 };
int vertexIds599[] = { 819, 821, 856, 854 };
int vertexIds600[] = { 849, 850, 815, 814 };
int vertexIds601[] = { 851, 849, 814, 816 };
int vertexIds602[] = { 852, 851, 816, 817 };
int vertexIds603[] = { 842, 594, 604, 841 };
int vertexIds604[] = { 604, 465, 843, 841 };
int vertexIds605[] = { 844, 466, 594, 842 };
int vertexIds606[] = { 618, 615, 840, 839 };
int vertexIds607[] = { 833, 647, 646, 834 };
int vertexIds608[] = { 275, 698, 1362, 1366, 1369, 1365 };
int vertexIds609[] = { 546, 485, 858, 857 };
int vertexIds610[] = { 488, 861, 858, 485 };
int vertexIds611[] = { 546, 857, 859, 59 };
int vertexIds612[] = { 1278, 636, 637, 1280 };
int vertexIds613[] = { 637, 636, 284, 613 };
int vertexIds614[] = { 613, 284, 1402, 1403, 1404, 1405 };
int vertexIds615[] = { 707, 1363, 1362, 698, 700 };
int vertexIds616[] = { 831, 486, 545, 106, 108 };
int vertexIds617[] = { 826, 512, 583, 827 };
int vertexIds618[] = { 88, 90, 89, 87 };
int vertexIds619[] = { 201, 822, 203, 202 };
int vertexIds620[] = { 571, 823, 1422, 517 };
int vertexIds621[] = { 1421, 1422, 823, 518 };
int vertexIds622[] = { 824, 823, 571, 568, 136 };
int vertexIds623[] = { 823, 824, 565, 135, 564, 518 };
int vertexIds624[] = { 565, 824, 136, 567, 566 };
int vertexIds625[] = { 566, 567, 825, 206 };
int vertexIds626[] = { 807, 841, 843, 808 };
int vertexIds627[] = { 809, 842, 841, 807 };
int vertexIds628[] = { 804, 1154, 1389, 1390, 1391 };
int vertexIds629[] = { 287, 804, 806 };
int vertexIds630[] = { 1391, 1392, 806, 804 };
int vertexIds631[] = { 286, 287, 806, 806, 1392, 288 };
int vertexIds632[] = { 876, 665, 695, 875 };
int vertexIds633[] = { 873, 877, 697, 694 };
int vertexIds634[] = { 1358, 1359, 803, 802 };
int vertexIds635[] = { 1360, 279, 803, 1359 };
int vertexIds636[] = { 186, 302, 299, 185 };
int vertexIds637[] = { 188, 296, 297, 187 };
int vertexIds638[] = { 800, 720, 790, 326, 799 };
int vertexIds639[] = { 190, 319, 320, 189 };
int vertexIds640[] = { 314, 312, 311, 1250 };
int vertexIds641[] = { 1331, 1250, 311, 1089, 711 };
int vertexIds642[] = { 1250, 1331, 1084, 1087, 1086 };
int vertexIds643[] = { 318, 307, 796, 795 };
int vertexIds644[] = { 377, 318, 795, 794 };
int vertexIds645[] = { 154, 377, 794, 793 };
int vertexIds646[] = { 795, 716, 717, 794 };
int vertexIds647[] = { 325, 154, 793, 792 };
int vertexIds648[] = { 718, 793, 794, 717 };
int vertexIds649[] = { 792, 793, 718, 719 };
int vertexIds650[] = { 191, 323, 324, 192 };
int vertexIds651[] = { 329, 330, 789, 788 };
int vertexIds652[] = { 789, 328, 327, 788 };
int vertexIds653[] = { 780, 782, 783, 783, 725, 726 };
int vertexIds654[] = { 779, 781, 782, 780 };
int vertexIds655[] = { 778, 777, 779, 780 };
int vertexIds656[] = { 781, 779, 334, 337 };
int vertexIds657[] = { 775, 777, 778, 776 };
int vertexIds658[] = { 726, 727, 778, 780 };
int vertexIds659[] = { 427, 334, 779, 777 };
int vertexIds660[] = { 766, 768, 767, 759 };
int vertexIds661[] = { 759, 767, 734, 758 };
int vertexIds662[] = { 733, 734, 767 };
int vertexIds663[] = { 757, 758, 734, 735 };
int vertexIds664[] = { 773, 775, 776, 774 };
int vertexIds665[] = { 728, 776, 778, 727 };
int vertexIds666[] = { 429, 427, 777, 775 };
int vertexIds667[] = { 771, 773, 774, 772 };
int vertexIds668[] = { 729, 774, 776, 728 };
int vertexIds669[] = { 429, 775, 773, 436 };
int vertexIds670[] = { 769, 771, 772, 770 };
int vertexIds671[] = { 774, 729, 730, 772 };
int vertexIds672[] = { 436, 773, 771, 379 };
int vertexIds673[] = { 766, 769, 770, 768 };
int vertexIds674[] = { 772, 730, 731, 770 };
int vertexIds675[] = { 381, 379, 771, 769 };
int vertexIds676[] = { 770, 731, 732, 768 };
int vertexIds677[] = { 381, 769, 766, 442 };
int vertexIds678[] = { 767, 768, 732, 733 };
int vertexIds679[] = { 442, 766, 759, 333 };
int vertexIds680[] = { 755, 383, 451, 450, 438, 756 };
int vertexIds681[] = { 449, 452, 448, 450, 451 };
int vertexIds682[] = { 765, 452, 448, 449, 764 };
int vertexIds683[] = { 765, 764, 117, 118 };
int vertexIds684[] = { 760, 762, 763, 761 };
int vertexIds685[] = { 430, 1022, 760, 761 };
int vertexIds686[] = { 196, 419, 758, 757 };
int vertexIds687[] = { 333, 759, 758, 419 };
int vertexIds688[] = { 438, 196, 757, 756 };
int vertexIds689[] = { 736, 756, 757, 735 };
int vertexIds690[] = { 430, 383, 755, 754 };
int vertexIds691[] = { 756, 736, 737, 755 };
int vertexIds692[] = { 741, 754, 755, 737 };
int vertexIds693[] = { 752, 198, 435, 753 };
int vertexIds694[] = { 751, 385, 198, 752 };
int vertexIds695[] = { 742, 743, 752, 753 };
int vertexIds696[] = { 750, 200, 385, 751 };
int vertexIds697[] = { 743, 744, 751, 752 };
int vertexIds698[] = { 749, 348, 200, 750 };
int vertexIds699[] = { 744, 745, 750, 751 };
int vertexIds700[] = { 745, 746, 749, 750 };
int vertexIds701[] = { 345, 347, 349, 350 };
int vertexIds702[] = { 199, 745, 744, 384 };
int vertexIds703[] = { 744, 743, 197, 384 };
int vertexIds704[] = { 433, 197, 743, 742 };
int vertexIds705[] = { 739, 263, 262, 738 };
int vertexIds706[] = { 294, 295, 739, 738 };
int vertexIds707[] = { 735, 195, 439, 736 };
int vertexIds708[] = { 737, 736, 439, 382 };
int vertexIds709[] = { 734, 418, 195, 735 };
int vertexIds710[] = { 733, 336, 418, 734 };
int vertexIds711[] = { 732, 440, 336, 733 };
int vertexIds712[] = { 731, 380, 440, 732 };
int vertexIds713[] = { 730, 378, 380, 731 };
int vertexIds714[] = { 729, 437, 378, 730 };
int vertexIds715[] = { 728, 428, 437, 729 };
int vertexIds716[] = { 335, 426, 727, 726 };
int vertexIds717[] = { 728, 727, 426, 428 };
int vertexIds718[] = { 726, 725, 338, 335 };
int vertexIds719[] = { 332, 722, 723, 331 };
int vertexIds720[] = { 719, 718, 153, 321 };
int vertexIds721[] = { 718, 717, 376, 153 };
int vertexIds722[] = { 717, 716, 317, 376 };
int vertexIds723[] = { 716, 715, 308, 317 };
int vertexIds724[] = { 715, 714, 310, 308 };
int vertexIds725[] = { 304, 712, 713, 306 };
int vertexIds726[] = { 713, 712, 312, 314 };
int vertexIds727[] = { 707, 279, 1364, 1363 };
int vertexIds728[] = { 705, 375, 148, 706 };
int vertexIds729[] = { 704, 150, 375, 705 };
int vertexIds730[] = { 701, 702, 705, 706 };
int vertexIds731[] = { 374, 702, 701, 147 };
int vertexIds732[] = { 424, 425, 276, 293 };
int vertexIds733[] = { 693, 597, 600, 580, 577 };
int vertexIds734[] = { 578, 581, 597, 693 };
int vertexIds735[] = { 596, 599, 600, 597 };
int vertexIds736[] = { 401, 398, 399, 403 };
int vertexIds737[] = { 1266, 1267, 403, 399 };
int vertexIds738[] = { 366, 1385, 643, 144 };
int vertexIds739[] = { 687, 689, 688, 686 };
int vertexIds740[] = { 685, 687, 686, 684 };
int vertexIds741[] = { 367, 689, 687, 146 };
int vertexIds742[] = { 688, 649, 650, 686 };
int vertexIds743[] = { 683, 685, 684, 682 };
int vertexIds744[] = { 146, 687, 685, 368 };
int vertexIds745[] = { 686, 650, 651, 684 };
int vertexIds746[] = { 680, 681, 683, 682 };
int vertexIds747[] = { 368, 685, 683, 360 };
int vertexIds748[] = { 652, 682, 684, 651 };
int vertexIds749[] = { 678, 679, 681, 680 };
int vertexIds750[] = { 683, 681, 358, 360 };
int vertexIds751[] = { 652, 653, 680, 682 };
int vertexIds752[] = { 676, 677, 679, 678 };
int vertexIds753[] = { 681, 679, 370, 358 };
int vertexIds754[] = { 653, 654, 678, 680 };
int vertexIds755[] = { 674, 675, 677, 676 };
int vertexIds756[] = { 679, 677, 356, 370 };
int vertexIds757[] = { 654, 655, 676, 678 };
int vertexIds758[] = { 672, 673, 675, 674 };
int vertexIds759[] = { 677, 675, 372, 356 };
int vertexIds760[] = { 655, 656, 674, 676 };
int vertexIds761[] = { 670, 671, 673, 672 };
int vertexIds762[] = { 675, 673, 354, 372 };
int vertexIds763[] = { 656, 657, 672, 674 };
int vertexIds764[] = { 673, 671, 259, 354 };
int vertexIds765[] = { 668, 669, 671, 670 };
int vertexIds766[] = { 657, 658, 670, 672 };
int vertexIds767[] = { 658, 659, 668, 670 };
int vertexIds768[] = { 259, 671, 669, 261 };
int vertexIds769[] = { 667, 669, 668, 666 };
int vertexIds770[] = { 661, 666, 668, 659 };
int vertexIds771[] = { 669, 667, 662, 261 };
int vertexIds772[] = { 257, 256, 291, 290 };
int vertexIds773[] = { 255, 254, 663, 664 };
int vertexIds774[] = { 663, 289, 292, 664 };
int vertexIds775[] = { 659, 658, 258, 260 };
int vertexIds776[] = { 258, 658, 657, 355 };
int vertexIds777[] = { 355, 657, 656, 373 };
int vertexIds778[] = { 373, 656, 655, 357 };
int vertexIds779[] = { 357, 655, 654, 371 };
int vertexIds780[] = { 359, 371, 654, 653 };
int vertexIds781[] = { 361, 359, 653, 652 };
int vertexIds782[] = { 652, 651, 369, 361 };
int vertexIds783[] = { 651, 650, 145, 369 };
int vertexIds784[] = { 650, 649, 366, 145 };
int vertexIds785[] = { 643, 121, 645, 644 };
int vertexIds786[] = { 569, 568, 571, 572 };
int vertexIds787[] = { 286, 288, 180, 179 };
int vertexIds788[] = { 463, 801, 316, 464 };
int vertexIds789[] = { 116, 115, 444, 446 };
int vertexIds790[] = { 431, 455, 457, 1024 };
int vertexIds791[] = { 453, 454, 763, 762 };
int vertexIds792[] = { 119, 120, 458, 456 };
int vertexIds793[] = { 194, 193, 327, 328 };
int vertexIds794[] = { 274, 273, 425, 424 };
int vertexIds795[] = { 142, 340, 343, 143 };
int vertexIds796[] = { 125, 124, 123, 122 };
int vertexIds797[] = { 265, 264, 184, 183 };
int vertexIds798[] = { 411, 410, 413, 1265 };
int vertexIds799[] = { 409, 407, 405, 404 };
int vertexIds800[] = { 406, 407, 409, 408 };
int vertexIds801[] = { 604, 638, 639, 465 };
int vertexIds802[] = { 268, 913, 911, 269 };
int vertexIds803[] = { 271, 270, 910, 1272, 909 };
int vertexIds804[] = { 623, 625, 622, 621 };
int vertexIds805[] = { 1278, 619, 622, 625, 636 };
int vertexIds806[] = { 636, 625, 244, 284 };
int vertexIds807[] = { 628, 629, 633, 632 };
int vertexIds808[] = { 633, 249, 247, 632 };
int vertexIds809[] = { 627, 628, 632, 626 };
int vertexIds810[] = { 632, 247, 238, 626 };
int vertexIds811[] = { 624, 626, 238, 240 };
int vertexIds812[] = { 246, 248, 629, 628 };
int vertexIds813[] = { 239, 246, 628, 627 };
int vertexIds814[] = { 617, 241, 239, 627 };
int vertexIds815[] = { 626, 624, 620, 617, 627 };
int vertexIds816[] = { 625, 623, 614, 244 };
int vertexIds817[] = { 619, 245, 615, 618 };
int vertexIds818[] = { 840, 615, 397, 396 };
int vertexIds819[] = { 237, 236, 243, 242 };
int vertexIds820[] = { 606, 607, 918, 917 };
int vertexIds821[] = { 592, 590, 938, 937, 939 };
int vertexIds822[] = { 364, 602, 603, 140 };
int vertexIds823[] = { 138, 601, 602, 364 };
int vertexIds824[] = { 603, 602, 586, 587 };
int vertexIds825[] = { 602, 601, 585, 586 };
int vertexIds826[] = { 598, 599, 596, 595 };
int vertexIds827[] = { 129, 529, 599, 598 };
int vertexIds828[] = { 599, 529, 580, 600 };
int vertexIds829[] = { 533, 595, 596, 532 };
int vertexIds830[] = { 532, 596, 597, 581 };
int vertexIds831[] = { 219, 166, 165, 218 };
int vertexIds832[] = { 216, 163, 164, 217 };
int vertexIds833[] = { 132, 533, 532, 530 };
int vertexIds834[] = { 591, 592, 939, 940 };
int vertexIds835[] = { 586, 365, 141, 587 };
int vertexIds836[] = { 585, 139, 365, 586 };
int vertexIds837[] = { 228, 229, 461, 462 };
int vertexIds838[] = { 421, 230, 231, 420 };
int vertexIds839[] = { 393, 392, 388, 389 };
int vertexIds840[] = { 387, 390, 391, 386 };
int vertexIds841[] = { 397, 176, 175, 396 };
int vertexIds842[] = { 395, 394, 178, 177 };
int vertexIds843[] = { 282, 242, 243, 283 };
int vertexIds844[] = { 226, 227, 174, 173 };
int vertexIds845[] = { 224, 171, 172, 225 };
int vertexIds846[] = { 222, 223, 170, 169 };
int vertexIds847[] = { 221, 220, 167, 168 };
int vertexIds848[] = { 250, 251, 253, 252 };
int vertexIds849[] = { 827, 583, 509, 85, 92 };
int vertexIds850[] = { 572, 571, 517, 516 };
int vertexIds851[] = { 133, 519, 516, 517, 134 };
int vertexIds852[] = { 582, 530, 532, 581 };
int vertexIds853[] = { 579, 582, 581, 578 };
int vertexIds854[] = { 576, 580, 528 };
int vertexIds855[] = { 575, 576, 528, 527 };
int vertexIds856[] = { 523, 577, 576, 575 };
int vertexIds857[] = { 570, 573, 126, 128 };
int vertexIds858[] = { 573, 520, 531, 574 };
int vertexIds859[] = { 126, 573, 574, 523 };
int vertexIds860[] = { 515, 569, 570, 128 };
int vertexIds861[] = { 515, 136, 568, 569 };
int vertexIds862[] = { 514, 518, 564, 563 };
int vertexIds863[] = { 131, 563, 564, 135 };
int vertexIds864[] = { 83, 84, 86, 70 };
int vertexIds865[] = { 92, 507, 558, 827 };
int vertexIds866[] = { 557, 504, 505, 558 };
int vertexIds867[] = { 500, 557, 558, 507 };
int vertexIds868[] = { 558, 505, 826, 827 };
int vertexIds869[] = { 66, 56, 490, 489 };
int vertexIds870[] = { 491, 490, 56, 61 };
int vertexIds871[] = { 78, 60, 488, 544 };
int vertexIds872[] = { 550, 495, 503, 553 };
int vertexIds873[] = { 554, 553, 503, 502 };
int vertexIds874[] = { 496, 494, 553, 554 };
int vertexIds875[] = { 549, 493, 495, 550 };
int vertexIds876[] = { 65, 550, 553, 494 };
int vertexIds877[] = { 62, 551, 552, 64 };
int vertexIds878[] = { 58, 64, 552, 549 };
int vertexIds879[] = { 492, 493, 549, 552 };
int vertexIds880[] = { 65, 58, 549, 550 };
int vertexIds881[] = { 55, 548, 551, 62 };
int vertexIds882[] = { 552, 551, 491, 492 };
int vertexIds883[] = { 547, 487, 1484, 548 };
int vertexIds884[] = { 67, 547, 548, 55 };
int vertexIds885[] = { 545, 546, 59, 106 };
int vertexIds886[] = { 485, 546, 545, 486 };
int vertexIds887[] = { 101, 475, 543, 482, 542 };
int vertexIds888[] = { 469, 537, 535, 473 };
int vertexIds889[] = { 104, 1299, 472, 535, 537 };
int vertexIds890[] = { 534, 538, 535, 472 };
int vertexIds891[] = { 536, 470, 473, 535, 538 };
int vertexIds892[] = { 534, 471, 102, 536, 538 };
int vertexIds893[] = { 133, 127, 520, 519 };
int vertexIds894[] = { 422, 423, 527, 528 };
int vertexIds895[] = { 266, 525, 526, 267 };
int vertexIds896[] = { 215, 521, 522, 214 };
int vertexIds897[] = { 204, 206, 825, 205 };
int vertexIds898[] = { 280, 207, 1295, 1178 };
int vertexIds899[] = { 828, 508, 512, 826 };
int vertexIds900[] = { 505, 506, 828, 826 };
int vertexIds901[] = { 504, 501, 506, 505 };
int vertexIds902[] = { 502, 503, 96, 497 };
int vertexIds903[] = { 503, 495, 96 };
int vertexIds904[] = { 96, 495, 493, 57 };
int vertexIds905[] = { 63, 57, 493, 492 };
int vertexIds906[] = { 61, 63, 492, 491 };
int vertexIds907[] = { 71, 79, 110, 112 };
int vertexIds908[] = { 103, 105, 99, 98 };
int vertexIds909[] = { 460, 215, 214, 459 };
int vertexIds910[] = { 280, 155, 156, 207 };
int vertexIds911[] = { 209, 158, 157, 208 };
int vertexIds912[] = { 211, 162, 161, 210 };
int vertexIds913[] = { 159, 160, 212, 213 };
int vertexIds914[] = { 93, 95, 94, 97 };
int vertexIds915[] = { 72, 73, 75, 74 };
int vertexIds916[] = { 47, 986, 987, 42 };
int vertexIds917[] = { 14, 46, 988, 989 };
int vertexIds918[] = { 990, 986, 47, 13 };
int vertexIds919[] = { 987, 988, 46, 42 };
int vertexIds920[] = { 51, 54, 53 };
int vertexIds921[] = { 44, 54, 47, 42 };
int vertexIds922[] = { 54, 51, 13, 47 };
int vertexIds923[] = { 48, 44, 42, 46 };
int vertexIds924[] = { 48, 46, 14, 15 };
int vertexIds925[] = { 43, 44, 48, 49 };
int vertexIds926[] = { 40, 30, 32, 37 };
int vertexIds927[] = { 32, 12, 38, 37 };
int vertexIds928[] = { 2, 36, 35, 3 };
int vertexIds929[] = { 36, 19, 21, 35 };
int vertexIds930[] = { 26, 25, 34, 33 };
int vertexIds931[] = { 34, 4, 5, 33 };
int vertexIds932[] = { 1193, 1191, 25, 26 };
int vertexIds933[] = { 18, 20, 21, 19 };

AttrPoly polys[] = {
    {   /* [0] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds0,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [1] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds1,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [2] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds2,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [3] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds3,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [4] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds4,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [5] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds5,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [6] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds6,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [7] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds7,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(1),
    },
    {   /* [8] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds8,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [9] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds9,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [10] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds10,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [11] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds11,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [12] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds12,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [13] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds13,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(1),
    },
    {   /* [14] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds14,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [15] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds15,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [16] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds16,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [17] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds17,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [18] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds18,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [19] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds19,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [20] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds20,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [21] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds21,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [22] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds22,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [23] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds23,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [24] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds24,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [25] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds25,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [26] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds26,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [27] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds27,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [28] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds28,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [29] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds29,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(34),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [30] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds30,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [31] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds31,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(34),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [32] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds32,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(32),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [33] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds33,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [34] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds34,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [35] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds35,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [36] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds36,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(4),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [37] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds37,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [38] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds38,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [39] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds39,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [40] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds40,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [41] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds41,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(13),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [42] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds42,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [43] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds43,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [44] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds44,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(20),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [45] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds45,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [46] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds46,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [47] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds47,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [48] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds48,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [49] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds49,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [50] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds50,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [51] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds51,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [52] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds52,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(11),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [53] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds53,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [54] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds54,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [55] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds55,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [56] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds56,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(11),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [57] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds57,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [58] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds58,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [59] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds59,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [60] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds60,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(11),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [61] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds61,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [62] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds62,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [63] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds63,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [64] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds64,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [65] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds65,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [66] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds66,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [67] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds67,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [68] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds68,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [69] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds69,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [70] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds70,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [71] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds71,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(102),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [72] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds72,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [73] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds73,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [74] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds74,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [75] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds75,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [76] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds76,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [77] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds77,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [78] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds78,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(3),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [79] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds79,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [80] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds80,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(3),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [81] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds81,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(3),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [82] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds82,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [83] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds83,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [84] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds84,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [85] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds85,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [86] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds86,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [87] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds87,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [88] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds88,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [89] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds89,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [90] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds90,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(79),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [91] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds91,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [92] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds92,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [93] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds93,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [94] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds94,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [95] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds95,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [96] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds96,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(77),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [97] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds97,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [98] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds98,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [99] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds99,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(72),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [100] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds100,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [101] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds101,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [102] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds102,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(72),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [103] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds103,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [104] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds104,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [105] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds105,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [106] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds106,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(70),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [107] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds107,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [108] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds108,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(70),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [109] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds109,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [110] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds110,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [111] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds111,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(66),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [112] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds112,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [113] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds113,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(66),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [114] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds114,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [115] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds115,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [116] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds116,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [117] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds117,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(64),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [118] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds118,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [119] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds119,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(88),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [120] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds120,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_SIGNAL(88),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [121] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds121,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(88),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [122] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds122,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(88),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3) | 0x1,
    },
    {   /* [123] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds123,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3) | 0x1,
    },
    {   /* [124] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds124,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(88),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(4),
    },
    {   /* [125] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds125,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(4),
    },
    {   /* [126] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds126,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(88),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [127] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds127,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [128] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds128,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(88),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [129] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds129,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [130] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds130,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(12),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [131] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds131,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(88),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [132] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds132,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(88),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [133] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds133,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [134] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds134,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [135] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds135,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [136] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds136,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_SIGNAL(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [137] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds137,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [138] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds138,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_SIGNAL(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [139] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds139,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [140] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds140,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_SIGNAL(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [141] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds141,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(12),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [142] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds142,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [143] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds143,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [144] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds144,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [145] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds145,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(12),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [146] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds146,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [147] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds147,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(46),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [148] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds148,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [149] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds149,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(46),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [150] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds150,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [151] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds151,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [152] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds152,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [153] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds153,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(45),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [154] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds154,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(45),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [155] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds155,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [156] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds156,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [157] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds157,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [158] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds158,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [159] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds159,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [160] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds160,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [161] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds161,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [162] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds162,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [163] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds163,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [164] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds164,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [165] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds165,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [166] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds166,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [167] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds167,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [168] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds168,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(36),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [169] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds169,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(36),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [170] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds170,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [171] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds171,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [172] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds172,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [173] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds173,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(34),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [174] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds174,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [175] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds175,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [176] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds176,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(34),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [177] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds177,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(34),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3) | 0x1,
    },
    {   /* [178] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds178,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(34),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [179] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds179,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [180] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds180,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [181] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds181,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [182] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds182,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [183] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds183,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [184] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds184,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [185] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds185,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(32),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(5),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [186] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds186,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(32),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(5),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [187] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds187,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(109),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [188] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds188,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(109),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [189] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds189,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [190] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds190,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(25),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [191] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds191,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [192] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds192,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [193] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds193,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(25),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [194] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds194,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [195] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds195,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(23),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [196] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds196,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [197] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds197,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(23),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [198] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds198,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [199] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds199,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [200] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds200,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [201] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds201,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [202] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds202,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [203] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds203,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(20),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [204] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds204,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [205] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds205,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [206] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds206,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [207] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds207,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [208] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds208,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [209] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds209,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(20),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [210] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds210,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [211] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds211,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [212] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds212,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [213] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds213,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [214] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds214,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [215] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds215,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [216] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds216,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [217] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds217,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [218] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds218,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [219] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds219,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [220] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds220,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [221] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds221,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [222] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds222,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [223] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds223,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [224] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds224,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(14),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [225] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds225,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [226] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds226,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [227] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds227,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(14),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [228] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds228,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [229] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds229,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(14),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [230] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds230,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(14),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [231] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds231,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [232] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds232,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [233] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds233,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [234] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds234,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [235] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds235,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(11),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [236] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds236,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(104),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3) | 0x1,
    },
    {   /* [237] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds237,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(6),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [238] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds238,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [239] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds239,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [240] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds240,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [241] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds241,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [242] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds242,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3) | 0x1,
    },
    {   /* [243] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds243,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3) | 0x1,
    },
    {   /* [244] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds244,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(104),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [245] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds245,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(102),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [246] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds246,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [247] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds247,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3) | 0x1,
    },
    {   /* [248] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds248,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(7),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3) | 0x1,
    },
    {   /* [249] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds249,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(7),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [250] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds250,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [251] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds251,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [252] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds252,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_SIGNAL(7),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [253] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds253,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [254] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds254,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [255] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds255,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [256] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds256,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [257] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds257,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [258] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds258,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [259] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds259,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [260] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds260,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(68),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [261] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds261,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [262] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds262,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [263] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds263,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(66),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [264] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds264,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [265] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds265,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [266] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds266,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [267] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds267,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [268] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds268,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [269] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds269,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [270] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds270,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [271] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds271,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [272] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds272,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [273] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds273,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [274] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds274,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [275] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds275,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [276] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds276,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [277] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds277,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(57),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [278] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds278,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [279] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds279,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [280] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds280,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [281] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds281,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [282] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds282,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(54),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [283] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds283,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [284] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds284,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [285] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds285,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [286] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds286,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [287] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds287,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(48),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [288] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds288,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(48),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [289] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds289,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [290] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds290,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [291] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds291,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [292] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds292,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [293] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds293,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [294] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds294,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [295] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds295,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [296] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds296,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [297] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds297,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [298] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds298,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(12),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [299] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds299,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(12),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [300] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds300,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [301] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds301,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [302] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds302,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [303] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds303,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(46),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [304] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds304,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [305] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds305,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(45),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [306] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds306,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [307] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds307,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [308] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds308,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [309] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds309,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [310] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds310,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(34),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [311] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds311,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(32),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [312] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds312,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(32),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [313] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds313,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [314] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds314,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(109),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [315] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds315,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [316] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds316,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(29),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [317] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds317,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [318] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds318,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(28),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [319] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds319,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [320] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds320,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [321] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds321,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [322] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds322,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(25),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [323] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds323,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [324] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds324,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(23),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [325] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds325,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [326] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds326,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [327] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds327,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [328] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds328,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [329] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds329,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(13),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [330] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds330,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [331] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds331,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [332] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds332,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(11),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [333] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds333,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [334] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds334,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [335] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds335,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [336] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds336,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [337] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds337,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [338] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds338,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(1),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [339] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds339,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [340] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds340,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [341] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds341,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_SIGNAL(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [342] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds342,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [343] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds343,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [344] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds344,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [345] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds345,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [346] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds346,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(12),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [347] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds347,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [348] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds348,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [349] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds349,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [350] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds350,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [351] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds351,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [352] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds352,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(46),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [353] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds353,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [354] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds354,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(45),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [355] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds355,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(13),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [356] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds356,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [357] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds357,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [358] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds358,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [359] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds359,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [360] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds360,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(3),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [361] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds361,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [362] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds362,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [363] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds363,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [364] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds364,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(1),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [365] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds365,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [366] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds366,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [367] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds367,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [368] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds368,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [369] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds369,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [370] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds370,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [371] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds371,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [372] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds372,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [373] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds373,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(77),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [374] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds374,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(77),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [375] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds375,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [376] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds376,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [377] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds377,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(70),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [378] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds378,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(70),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [379] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds379,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [380] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds380,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [381] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds381,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [382] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds382,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [383] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds383,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(68),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [384] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds384,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [385] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds385,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [386] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds386,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [387] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds387,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(66),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [388] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds388,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [389] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds389,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(60),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [390] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds390,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(57),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [391] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds391,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [392] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds392,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(57),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [393] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds393,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [394] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds394,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [395] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds395,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(58),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [396] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds396,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [397] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds397,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(57),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [398] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds398,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(54),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [399] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds399,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [400] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds400,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(54),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [401] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds401,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [402] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds402,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [403] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds403,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [404] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds404,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [405] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds405,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [406] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds406,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [407] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds407,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [408] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds408,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [409] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds409,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [410] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds410,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [411] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds411,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(4),
    },
    {   /* [412] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds412,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [413] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds413,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [414] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds414,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [415] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds415,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [416] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds416,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3) | 0x1,
    },
    {   /* [417] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds417,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(4),
    },
    {   /* [418] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds418,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [419] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds419,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [420] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds420,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(32),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [421] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds421,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [422] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds422,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [423] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds423,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(29),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [424] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds424,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [425] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds425,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [426] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds426,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [427] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds427,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [428] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds428,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [429] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds429,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [430] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds430,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(28),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [431] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds431,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [432] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds432,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [433] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds433,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [434] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds434,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [435] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds435,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [436] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds436,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(25),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [437] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds437,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [438] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds438,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [439] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds439,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [440] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds440,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [441] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds441,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [442] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds442,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [443] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds443,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [444] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds444,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [445] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds445,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [446] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds446,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [447] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds447,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [448] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds448,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [449] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds449,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [450] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds450,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [451] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds451,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [452] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds452,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [453] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds453,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [454] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds454,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [455] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds455,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [456] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds456,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [457] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds457,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(23),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [458] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds458,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [459] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds459,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [460] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds460,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(20),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [461] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds461,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(6),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [462] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds462,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [463] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds463,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [464] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds464,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [465] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds465,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [466] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds466,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [467] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds467,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [468] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds468,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [469] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds469,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [470] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds470,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [471] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds471,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [472] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds472,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [473] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds473,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [474] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds474,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [475] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds475,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [476] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds476,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [477] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds477,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [478] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds478,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [479] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds479,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [480] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds480,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(9),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [481] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds481,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_SIGNAL(9),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [482] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds482,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_SIGNAL(9),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [483] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds483,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [484] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds484,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [485] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds485,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [486] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds486,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [487] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds487,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [488] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds488,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [489] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds489,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_SIGNAL(7),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [490] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds490,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [491] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds491,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(7),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [492] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds492,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [493] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds493,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [494] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds494,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [495] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds495,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [496] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds496,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [497] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds497,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [498] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds498,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [499] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds499,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [500] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds500,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [501] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds501,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [502] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds502,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [503] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds503,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [504] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds504,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [505] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds505,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [506] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds506,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [507] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds507,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [508] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds508,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [509] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds509,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [510] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds510,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [511] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds511,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [512] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds512,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(94),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [513] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds513,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(94),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [514] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds514,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [515] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds515,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(94),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [516] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds516,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [517] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds517,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [518] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds518,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [519] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds519,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(4) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [520] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds520,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(4) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [521] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds521,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [522] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds522,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [523] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds523,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [524] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds524,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [525] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds525,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [526] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds526,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [527] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds527,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(5) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [528] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds528,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(5) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [529] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds529,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [530] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds530,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [531] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds531,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(12),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [532] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds532,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(4) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [533] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds533,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(5) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [534] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds534,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [535] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds535,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [536] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds536,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [537] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds537,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(5),
    },
    {   /* [538] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds538,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(12),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [539] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds539,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [540] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds540,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [541] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds541,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [542] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds542,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3) | 0x1,
    },
    {   /* [543] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds543,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [544] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds544,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3) | 0x1,
    },
    {   /* [545] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds545,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(68),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [546] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds546,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(68),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [547] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds547,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [548] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds548,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [549] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds549,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [550] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds550,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [551] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds551,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [552] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds552,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [553] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds553,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [554] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds554,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [555] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds555,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [556] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds556,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [557] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds557,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [558] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds558,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(58),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [559] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds559,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(58),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [560] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds560,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [561] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds561,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(58),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [562] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds562,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(58),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [563] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds563,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [564] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds564,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [565] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds565,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [566] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds566,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [567] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds567,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [568] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds568,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [569] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds569,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(54),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [570] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds570,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [571] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds571,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [572] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds572,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(4),
    },
    {   /* [573] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds573,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [574] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds574,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [575] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds575,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [576] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds576,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [577] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds577,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [578] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds578,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [579] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds579,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [580] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds580,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [581] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds581,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [582] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds582,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [583] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds583,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [584] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds584,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3) | 0x1,
    },
    {   /* [585] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds585,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [586] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds586,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [587] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds587,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [588] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds588,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [589] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds589,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [590] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds590,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [591] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds591,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [592] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds592,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [593] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds593,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [594] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds594,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [595] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds595,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [596] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds596,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [597] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds597,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [598] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds598,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [599] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds599,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [600] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds600,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [601] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds601,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [602] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds602,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [603] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds603,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [604] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds604,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [605] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds605,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [606] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds606,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [607] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds607,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [608] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds608,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(13),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [609] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds609,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [610] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds610,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [611] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds611,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [612] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds612,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [613] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds613,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [614] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds614,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [615] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds615,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(5),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [616] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds616,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(94),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [617] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds617,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [618] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds618,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [619] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds619,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [620] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds620,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(64),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [621] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds621,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [622] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds622,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(64),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [623] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds623,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [624] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds624,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [625] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds625,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [626] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds626,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [627] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds627,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [628] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds628,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(42),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [629] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds629,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [630] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds630,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(42),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [631] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds631,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [632] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds632,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [633] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds633,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [634] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds634,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(109),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [635] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds635,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(109),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [636] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds636,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [637] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds637,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [638] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds638,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(14),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [639] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds639,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [640] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds640,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [641] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds641,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [642] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds642,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [643] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds643,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [644] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds644,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [645] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds645,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [646] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds646,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [647] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds647,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [648] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds648,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [649] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds649,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [650] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds650,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [651] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds651,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(7),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [652] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds652,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(7),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [653] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds653,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [654] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds654,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [655] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds655,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [656] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds656,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [657] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds657,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [658] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds658,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [659] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds659,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [660] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds660,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(15),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [661] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds661,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [662] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds662,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [663] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds663,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [664] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds664,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [665] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds665,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [666] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds666,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [667] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds667,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [668] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds668,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [669] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds669,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [670] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds670,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(15),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [671] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds671,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [672] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds672,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(14),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [673] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds673,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(15),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [674] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds674,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(15),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [675] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds675,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(15),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [676] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds676,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(15),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [677] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds677,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(15),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [678] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds678,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(15),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [679] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds679,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(15),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [680] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds680,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [681] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds681,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(5),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [682] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds682,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(5),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [683] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds683,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [684] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds684,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(5),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [685] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds685,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(5),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [686] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds686,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [687] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds687,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [688] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds688,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [689] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds689,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [690] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds690,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [691] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds691,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [692] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds692,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [693] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds693,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [694] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds694,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [695] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds695,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [696] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds696,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [697] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds697,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [698] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds698,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [699] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds699,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [700] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds700,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [701] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds701,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [702] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds702,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [703] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds703,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [704] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds704,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [705] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds705,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(5),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [706] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds706,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(5),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [707] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds707,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [708] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds708,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [709] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds709,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [710] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds710,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [711] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds711,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(7),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [712] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds712,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(7),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [713] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds713,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(7),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [714] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds714,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(6),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [715] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds715,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(6),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [716] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds716,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(6),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [717] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds717,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(6),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [718] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds718,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(6),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [719] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds719,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [720] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds720,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [721] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds721,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [722] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds722,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [723] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds723,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [724] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds724,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [725] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds725,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [726] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds726,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [727] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds727,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(5),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [728] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds728,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [729] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds729,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [730] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds730,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [731] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds731,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [732] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds732,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [733] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds733,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(62),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [734] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds734,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(62),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [735] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds735,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(62),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [736] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds736,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [737] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds737,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [738] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds738,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [739] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds739,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [740] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds740,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [741] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds741,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [742] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds742,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [743] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds743,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [744] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds744,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [745] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds745,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [746] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds746,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [747] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds747,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [748] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds748,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [749] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds749,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [750] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds750,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [751] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds751,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [752] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds752,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [753] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds753,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [754] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds754,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [755] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds755,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [756] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds756,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [757] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds757,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [758] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds758,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [759] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds759,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [760] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds760,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [761] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds761,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [762] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds762,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [763] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds763,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [764] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds764,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [765] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds765,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [766] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds766,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [767] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds767,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [768] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds768,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [769] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds769,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [770] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds770,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [771] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds771,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [772] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds772,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [773] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds773,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [774] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds774,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(5),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [775] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds775,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [776] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds776,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [777] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds777,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [778] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds778,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [779] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds779,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [780] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds780,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [781] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds781,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [782] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds782,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [783] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds783,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [784] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds784,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [785] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds785,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [786] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds786,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(64),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [787] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds787,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [788] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds788,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [789] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds789,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [790] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds790,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [791] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds791,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [792] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds792,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [793] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds793,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [794] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds794,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [795] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds795,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [796] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds796,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [797] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds797,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [798] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds798,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [799] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds799,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [800] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds800,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [801] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds801,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [802] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds802,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [803] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds803,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [804] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds804,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [805] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds805,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(48),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [806] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds806,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(48),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [807] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds807,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(15),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [808] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds808,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(15),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [809] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds809,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [810] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds810,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [811] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds811,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [812] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds812,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(7),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [813] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds813,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [814] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds814,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [815] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds815,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [816] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds816,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(48),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [817] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds817,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [818] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds818,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [819] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds819,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [820] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds820,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(4),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [821] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds821,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [822] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds822,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [823] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds823,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [824] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds824,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [825] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds825,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [826] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds826,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [827] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds827,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [828] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds828,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(62),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [829] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds829,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [830] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds830,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(62),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [831] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds831,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [832] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds832,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [833] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds833,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [834] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds834,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [835] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds835,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [836] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds836,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [837] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds837,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [838] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds838,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [839] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds839,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [840] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds840,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [841] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds841,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [842] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds842,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [843] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds843,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [844] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds844,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [845] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds845,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [846] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds846,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [847] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds847,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [848] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds848,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [849] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds849,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [850] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds850,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(64),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [851] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds851,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [852] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds852,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [853] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds853,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(62),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [854] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds854,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [855] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds855,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [856] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds856,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [857] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds857,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [858] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds858,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [859] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds859,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [860] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds860,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [861] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds861,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(64),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [862] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds862,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [863] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds863,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [864] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds864,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [865] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds865,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [866] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds866,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [867] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds867,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [868] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds868,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [869] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds869,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [870] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds870,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [871] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds871,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [872] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds872,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [873] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds873,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [874] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds874,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [875] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds875,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [876] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds876,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [877] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds877,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [878] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds878,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [879] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds879,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [880] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds880,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(2),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [881] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds881,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [882] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds882,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [883] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds883,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [884] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds884,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [885] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds885,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(94),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [886] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds886,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(94),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(0),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [887] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds887,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [888] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds888,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [889] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds889,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(1),
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [890] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds890,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [891] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds891,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(80),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [892] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds892,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [893] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds893,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [894] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds894,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [895] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds895,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [896] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds896,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [897] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds897,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [898] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds898,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [899] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds899,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [900] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds900,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [901] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds901,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(72),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [902] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds902,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [903] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds903,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [904] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds904,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(10),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [905] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds905,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [906] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds906,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(9),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [907] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds907,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [908] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds908,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [909] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds909,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [910] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds910,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [911] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds911,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [912] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds912,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [913] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds913,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [914] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds914,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [915] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds915,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [916] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds916,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(4),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [917] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds917,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(4),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [918] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds918,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(11),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [919] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds919,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(4),
        /* attr1_0x0c       */ ATTR_BUS_HEADING(3),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [920] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds920,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [921] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds921,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(4),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [922] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds922,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(4),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [923] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds923,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(4),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [924] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds924,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(4),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [925] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds925,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [926] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds926,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(12),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [927] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds927,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(12),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [928] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds928,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [929] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds929,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(8),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [930] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds930,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_HEADING(6),
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [931] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds931,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [932] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds932,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [933] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds933,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONVEX,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
};
