#include "02e51c_attr_query.h"

extern int empty[];
extern int polyIds6[];
extern int polyIds31[];
extern int polyIds32[];
extern int polyIds33[];
extern int polyIds34[];
extern int polyIds36[];
extern int polyIds61[];
extern int polyIds62[];
extern int polyIds63[];
extern int polyIds64[];
extern int polyIds65[];
extern int polyIds66[];
extern int polyIds67[];
extern int polyIds68[];
extern int polyIds94[];
extern int polyIds96[];
extern int polyIds97[];
extern int polyIds98[];
extern int polyIds124[];
extern int polyIds125[];
extern int polyIds126[];
extern int polyIds127[];
extern int polyIds128[];
extern int polyIds154[];
extern int polyIds155[];
extern int polyIds156[];
extern int polyIds157[];
extern int polyIds184[];
extern int polyIds185[];
extern int polyIds186[];
extern int polyIds214[];
extern int polyIds215[];
extern int polyIds216[];
extern int polyIds244[];
extern int polyIds245[];
extern int polyIds246[];
extern int polyIds274[];
extern int polyIds275[];
extern int polyIds303[];
extern int polyIds304[];
extern int polyIds305[];
extern int polyIds306[];
extern int polyIds333[];
extern int polyIds334[];
extern int polyIds335[];
extern int polyIds363[];
extern int polyIds364[];
extern int polyIds365[];
extern int polyIds394[];
extern int polyIds395[];
extern int polyIds424[];
extern int polyIds425[];
extern int polyIds453[];
extern int polyIds454[];
extern int polyIds455[];
extern int polyIds456[];
extern int polyIds483[];
extern int polyIds484[];
extern int polyIds485[];
extern int polyIds486[];
extern int polyIds487[];
extern int polyIds488[];
extern int polyIds489[];
extern int polyIds513[];
extern int polyIds514[];
extern int polyIds517[];
extern int polyIds518[];
extern int polyIds519[];
extern int polyIds520[];
extern int polyIds521[];
extern int polyIds522[];
extern int polyIds523[];
extern int polyIds524[];
extern int polyIds525[];
extern int polyIds526[];
extern int polyIds527[];
extern int polyIds536[];
extern int polyIds550[];
extern int polyIds551[];
extern int polyIds552[];
extern int polyIds553[];
extern int polyIds556[];
extern int polyIds557[];
extern int polyIds565[];
extern int polyIds566[];
extern int polyIds567[];
extern int polyIds587[];
extern int polyIds588[];
extern int polyIds595[];
extern int polyIds596[];
extern int polyIds597[];
extern int polyIds617[];
extern int polyIds618[];
extern int polyIds619[];
extern int polyIds623[];
extern int polyIds624[];
extern int polyIds625[];
extern int polyIds626[];
extern int polyIds627[];
extern int polyIds628[];
extern int polyIds646[];
extern int polyIds647[];
extern int polyIds648[];
extern int polyIds649[];
extern int polyIds653[];
extern int polyIds654[];
extern int polyIds655[];
extern int polyIds656[];
extern int polyIds657[];
extern int polyIds675[];
extern int polyIds676[];
extern int polyIds677[];
extern int polyIds678[];
extern int polyIds679[];
extern int polyIds680[];
extern int polyIds681[];
extern int polyIds682[];
extern int polyIds683[];
extern int polyIds684[];
extern int polyIds685[];
extern int polyIds686[];
extern int polyIds703[];
extern int polyIds704[];
extern int polyIds705[];
extern int polyIds706[];
extern int polyIds709[];
extern int polyIds710[];
extern int polyIds711[];
extern int polyIds712[];
extern int polyIds713[];
extern int polyIds732[];
extern int polyIds733[];
extern int polyIds734[];
extern int polyIds735[];
extern int polyIds736[];
extern int polyIds739[];
extern int polyIds740[];
extern int polyIds741[];
extern int polyIds742[];
extern int polyIds743[];
extern int polyIds762[];
extern int polyIds763[];
extern int polyIds764[];
extern int polyIds765[];
extern int polyIds766[];
extern int polyIds767[];
extern int polyIds768[];
extern int polyIds769[];
extern int polyIds770[];
extern int polyIds771[];
extern int polyIds792[];
extern int polyIds793[];
extern int polyIds794[];
extern int polyIds797[];
extern int polyIds798[];
extern int polyIds799[];
extern int polyIds823[];
extern int polyIds824[];
extern int polyIds827[];
extern int polyIds828[];
extern int polyIds853[];
extern int polyIds854[];
extern int polyIds855[];
extern int polyIds857[];
extern int polyIds858[];
extern int polyIds859[];
extern int polyIds884[];
extern int polyIds885[];
extern int polyIds887[];
extern int polyIds888[];
extern int polyIds889[];
extern int polyIds915[];
extern int polyIds916[];
extern int polyIds917[];
extern int polyIds918[];
extern int polyIds919[];
extern int polyIds945[];
extern int polyIds946[];
extern int polyIds947[];
extern int polyIds948[];
extern int polyIds949[];
extern int polyIds976[];
extern int polyIds977[];
extern int polyIds978[];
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
extern int vertexIds934[];
extern int vertexIds935[];
extern int vertexIds936[];
extern int vertexIds937[];
extern int vertexIds938[];
extern int vertexIds939[];
extern int vertexIds940[];
extern int vertexIds941[];
extern int vertexIds942[];
extern int vertexIds943[];
extern int vertexIds944[];
extern int vertexIds945[];
extern int vertexIds946[];
extern int vertexIds947[];
extern int vertexIds948[];
extern AttrPoly polys[];

AttrGrid grid = {
    /* cellsX_0x00, cellsZ_0x04       */     30,     34,
    /* cellSizeX_0x08, cellSizeZ_0x0c */ 150.0f, 150.0f,
    /* cells_0x10                     */ cells,
    /* polys_0x14                     */ polys,
    /* verts_0x18                     */ verts,
};

int empty[] = { 0 };

int polyIds6[] = { 947 };
int polyIds31[] = { 203 };
int polyIds32[] = { 203 };
int polyIds33[] = { 203 };
int polyIds34[] = { 201, 203 };
int polyIds36[] = { 947 };
int polyIds61[] = { 203 };
int polyIds62[] = { 203 };
int polyIds63[] = { 203 };
int polyIds64[] = {
    201, 202, 203, 204, 239, 240, 241, 242, 243, 323, 324, 325, 326, 327, 328,
    329, 330, 331, 332,
};
int polyIds65[] = { 239, 241, 242, 668, 669, 671, 672, 673, 674, 897 };
int polyIds66[] = {
    8, 9, 10, 244, 245, 246, 247, 309, 310, 311, 312, 313, 314, 315, 316, 333,
    334, 335, 336, 337, 338, 339, 670, 671, 672, 674, 675, 897, 947,
};
int polyIds67[] = { 208, 244, 338, 339, 675 };
int polyIds68[] = { 208 };
int polyIds94[] = { 326 };
int polyIds96[] = { 309, 338, 339, 675, 931 };
int polyIds97[] = {
    11, 12, 13, 205, 206, 207, 208, 248, 249, 250, 291, 292, 297, 338, 339, 340,
    341, 342, 343, 344, 345, 346, 347, 348, 349, 350, 351, 352, 353, 354, 355,
    356, 357, 362, 365, 366, 675, 676, 677, 931,
};
int polyIds98[] = { 208 };
int polyIds124[] = { 377 };
int polyIds125[] = { 377 };
int polyIds126[] = {
    254, 255, 256, 293, 294, 302, 303, 304, 305, 309, 368, 370, 372, 373, 374,
    377, 683, 684, 931,
};
int polyIds127[] = {
    13, 251, 252, 253, 254, 255, 256, 297, 298, 299, 300, 301, 358, 359, 360,
    361, 362, 363, 364, 365, 366, 367, 368, 369, 370, 371, 372, 375, 376, 677,
    931, 932, 946,
};
int polyIds128[] = { 932 };
int polyIds154[] = { 377 };
int polyIds155[] = { 377 };
int polyIds156[] = {
    255, 295, 296, 304, 306, 307, 308, 320, 321, 322, 377, 678, 679, 680, 681,
    682, 683, 684, 685, 686, 687, 688, 689, 690, 691, 692,
};
int polyIds157[] = { 255, 946 };
int polyIds184[] = { 377 };
int polyIds185[] = { 317, 318, 319, 377 };
int polyIds186[] = { 296, 317, 318, 319, 320, 321, 322, 377 };
int polyIds214[] = { 377 };
int polyIds215[] = { 58, 61, 62, 317, 318, 319, 377 };
int polyIds216[] = { 317, 318, 319, 377 };
int polyIds244[] = {
    210, 223, 257, 258, 259, 260, 261, 262, 377, 378, 379, 380, 381, 382, 383,
    384, 385, 386, 387, 388,
};
int polyIds245[] = {
    14, 15, 16, 58, 59, 60, 61, 62, 209, 210, 211, 212, 213, 259, 377, 378, 383,
    384, 693,
};
int polyIds246[] = { 377 };
int polyIds274[] = {
    223, 226, 227, 228, 258, 386, 387, 388, 389, 694, 695, 696,
};
int polyIds275[] = { 16, 60, 209, 693 };
int polyIds303[] = { 224, 390, 392, 394, 395, 405, 406 };
int polyIds304[] = {
    214, 215, 216, 223, 224, 225, 226, 227, 228, 263, 264, 265, 390, 391, 392,
    393, 394, 395, 396, 397, 398, 399, 400, 401, 402, 407, 697, 700, 901, 902,
};
int polyIds305[] = {
    17, 18, 19, 214, 215, 216, 266, 267, 268, 269, 270, 271, 402, 408, 409, 410,
    411, 412, 700, 702,
};
int polyIds306[] = { 412 };
int polyIds333[] = { 395 };
int polyIds334[] = { 395, 698, 699, 700, 902 };
int polyIds335[] = { 18, 268, 422, 423, 698, 699, 700, 701, 703 };
int polyIds363[] = { 395, 404 };
int polyIds364[] = {
    3, 4, 5, 6, 7, 20, 395, 403, 404, 417, 419, 420, 427, 699, 706, 707, 708,
    709, 902,
};
int polyIds365[] = {
    7, 20, 21, 413, 414, 415, 416, 417, 418, 419, 420, 421, 422, 423, 424, 425,
    426, 699, 704, 705, 707, 708, 709, 710, 930,
};
int polyIds394[] = { 427, 709 };
int polyIds395[] = { 425, 709, 710, 930 };
int polyIds424[] = { 709, 713 };
int polyIds425[] = { 709, 710, 713, 714, 929, 930 };
int polyIds453[] = {
    131, 132, 133, 134, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149,
    150, 151, 152, 153, 154, 155, 157, 158,
};
int polyIds454[] = {
    153, 154, 155, 156, 158, 711, 713, 715, 716, 717, 718, 926, 927,
};
int polyIds455[] = {
    711, 712, 713, 714, 717, 718, 719, 720, 721, 734, 896, 925, 926, 928, 929,
};
int polyIds456[] = { 721, 734, 896 };
int polyIds483[] = {
    111, 112, 113, 114, 115, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126,
    127, 128, 129, 130, 132, 135, 136, 137, 138, 139, 140, 142,
};
int polyIds484[] = {
    64, 67, 68, 69, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 84, 711,
};
int polyIds485[] = {
    63, 64, 65, 66, 67, 68, 69, 70, 73, 80, 711, 712, 721, 734, 896, 928,
};
int polyIds486[] = { 721, 732, 733, 734, 895, 896 };
int polyIds487[] = { 730, 731, 732, 733, 894, 895 };
int polyIds488[] = { 730, 731, 893, 894 };
int polyIds489[] = { 893 };
int polyIds513[] = {
    98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 112, 114,
    115, 116,
};
int polyIds514[] = {
    75, 79, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97,
    98, 100, 102,
};
int polyIds517[] = { 730, 731 };
int polyIds518[] = { 728, 729, 730, 731, 893 };
int polyIds519[] = { 726, 727, 728, 729, 892, 893 };
int polyIds520[] = { 724, 725, 726, 727, 891, 892 };
int polyIds521[] = { 724, 725, 891 };
int polyIds522[] = { 906 };
int polyIds523[] = { 747, 748, 749, 751, 906, 907 };
int polyIds524[] = { 748, 750, 751, 752, 753, 755, 907, 915, 916 };
int polyIds525[] = {
    752, 754, 755, 756, 757, 758, 759, 760, 761, 763, 916, 917, 918, 919, 920,
};
int polyIds526[] = {
    760, 762, 763, 764, 765, 766, 767, 768, 769, 771, 784, 920, 921, 922, 923,
    924,
};
int polyIds527[] = { 784 };
int polyIds536[] = { 890 };
int polyIds550[] = { 724, 725, 891 };
int polyIds551[] = {
    722, 723, 724, 725, 735, 736, 737, 738, 739, 742, 891, 908, 909, 910,
};
int polyIds552[] = {
    738, 740, 741, 742, 743, 744, 745, 746, 906, 910, 911, 912, 913, 914,
};
int polyIds553[] = { 745, 746, 747, 749, 906 };
int polyIds556[] = { 52, 769, 770, 771, 772, 784, 924 };
int polyIds557[] = { 22, 23, 24, 52, 770, 772, 774, 782, 784 };
int polyIds565[] = { 51, 55, 56 };
int polyIds566[] = {
    2, 47, 48, 49, 51, 55, 195, 234, 235, 236, 237, 238, 570, 571, 572, 573,
    574, 575, 576, 577, 667, 890,
};
int polyIds567[] = { 234, 237, 238 };
int polyIds587[] = { 23, 24, 773, 774, 776, 782, 783 };
int polyIds588[] = { 773, 776, 778, 780, 783 };
int polyIds595[] = { 50, 51, 53, 54, 55, 56 };
int polyIds596[] = {
    0, 1, 2, 47, 48, 49, 50, 51, 53, 54, 55, 195, 196, 234, 236, 237, 238, 576,
    577, 667, 935, 937,
};
int polyIds597[] = { 234, 237, 238, 884, 885, 886, 887, 889, 935, 937 };
int polyIds617[] = { 773, 776 };
int polyIds618[] = {
    159, 160, 161, 162, 163, 438, 445, 446, 447, 773, 775, 776, 777, 778, 779,
    780, 781,
};
int polyIds619[] = { 447 };
int polyIds623[] = { 938 };
int polyIds624[] = { 900, 938 };
int polyIds625[] = { 229, 556, 900 };
int polyIds626[] = { 229, 232, 233, 556, 934, 937 };
int polyIds627[] = {
    229, 230, 231, 232, 233, 556, 559, 560, 561, 562, 563, 564, 565, 566, 567,
    568, 569, 664, 665, 666, 884, 885, 887, 888, 889, 936, 937,
};
int polyIds628[] = { 936 };
int polyIds646[] = { 431 };
int polyIds647[] = { 273, 451, 452, 453, 454, 456 };
int polyIds648[] = {
    25, 26, 27, 28, 272, 273, 274, 432, 433, 434, 435, 436, 437, 438, 439, 440,
    441, 442, 443, 444, 445, 446, 447, 448, 449, 450, 451, 454, 455, 456, 457,
    458, 459, 460, 461, 462, 463, 464, 785, 948,
};
int polyIds649[] = { 440, 444, 447 };
int polyIds653[] = { 938 };
int polyIds654[] = { 588, 591, 875, 878, 900, 905, 938 };
int polyIds655[] = {
    229, 544, 545, 546, 547, 548, 549, 550, 551, 552, 553, 554, 555, 556, 557,
    558, 588, 591, 875, 878, 881, 882, 883, 900, 905,
};
int polyIds656[] = { 229, 232, 233, 556, 557, 879, 880, 881, 882, 883 };
int polyIds657[] = { 229, 232, 233, 556 };
int polyIds675[] = { 276, 465, 467 };
int polyIds676[] = {
    275, 276, 277, 430, 431, 465, 466, 467, 468, 469, 470, 471, 472, 473, 474,
    476, 477, 478, 786,
};
int polyIds677[] = { 273, 275, 452, 453, 469, 470, 473, 474, 475, 786, 787 };
int polyIds678[] = { 273, 948 };
int polyIds679[] = { 598 };
int polyIds680[] = { 598 };
int polyIds681[] = { 287, 598, 867, 868 };
int polyIds682[] = { 287, 867, 868 };
int polyIds683[] = {
    287, 578, 579, 580, 581, 582, 583, 584, 585, 867, 868, 938, 939, 940,
};
int polyIds684[] = {
    579, 580, 583, 585, 586, 587, 588, 589, 590, 591, 872, 873, 874, 875, 876,
    877, 878, 905, 938,
};
int polyIds685[] = { 557, 588, 591, 875, 878, 905 };
int polyIds686[] = { 557 };
int polyIds703[] = { 899 };
int polyIds704[] = { 166, 793, 794, 899 };
int polyIds705[] = {
    166, 276, 428, 429, 465, 467, 479, 480, 481, 482, 483, 484, 485, 486, 487,
    488, 489, 788, 789, 790, 791, 792, 793, 794, 795, 796, 903,
};
int polyIds706[] = { 276, 465, 467, 903 };
int polyIds709[] = { 598 };
int polyIds710[] = { 598 };
int polyIds711[] = { 287, 598, 867, 868 };
int polyIds712[] = { 287, 867, 868 };
int polyIds713[] = { 287, 584, 867, 868, 940 };
int polyIds732[] = { 802, 803, 813 };
int polyIds733[] = {
    29, 30, 31, 32, 57, 167, 278, 279, 280, 492, 495, 496, 497, 498, 499, 500,
    501, 502, 503, 504, 797, 798, 799, 800, 801, 802, 803, 812, 813, 898, 899,
    945,
};
int polyIds734[] = {
    30, 32, 57, 164, 165, 166, 167, 168, 491, 492, 493, 494, 793, 794, 899, 904,
    945,
};
int polyIds735[] = { 166, 793, 794, 903 };
int polyIds736[] = { 903 };
int polyIds739[] = { 598, 656, 858, 859, 861 };
int polyIds740[] = { 593, 596, 597, 598, 656, 858, 859, 861 };
int polyIds741[] = {
    286, 287, 288, 289, 290, 592, 593, 594, 595, 596, 597, 598, 859, 861, 865,
    866, 867, 868, 869, 870, 871,
};
int polyIds742[] = { 287, 867, 868 };
int polyIds743[] = { 287, 867, 868 };
int polyIds762[] = {
    169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 509,
    521, 522, 802, 803, 804, 805, 806, 807, 808, 809, 810, 811, 813, 814,
};
int polyIds763[] = { 509, 530, 802, 803, 810, 811, 813, 815, 945 };
int polyIds764[] = { 530, 815, 904, 945 };
int polyIds765[] = { 903 };
int polyIds766[] = { 903 };
int polyIds767[] = { 197 };
int polyIds768[] = { 197 };
int polyIds769[] = { 197, 199, 200, 656, 657, 857, 858, 859, 860, 861 };
int polyIds770[] = { 656, 858, 859, 861 };
int polyIds771[] = { 859, 861 };
int polyIds792[] = { 509, 511, 810, 811 };
int polyIds793[] = {
    505, 506, 507, 508, 509, 510, 511, 512, 513, 514, 515, 516, 517, 523, 524,
    525, 526, 527, 528, 529, 530, 531, 532, 533, 810, 811, 815,
};
int polyIds794[] = { 516, 530, 815 };
int polyIds797[] = {
    44, 45, 197, 599, 600, 601, 602, 604, 605, 606, 607, 608, 856, 863, 864,
    943,
};
int polyIds798[] = { 44, 45, 46, 197, 198, 856, 862 };
int polyIds799[] = { 197, 198, 657, 857, 860, 862 };
int polyIds823[] = { 33, 34, 490, 516, 517, 518, 519, 520, 532, 533, 933 };
int polyIds824[] = { 33, 34, 490, 516, 518, 519, 933 };
int polyIds827[] = {
    217, 218, 219, 220, 221, 222, 599, 600, 602, 603, 605, 608, 661, 662, 663,
    848, 849, 850, 863,
};
int polyIds828[] = { 848, 849, 850 };
int polyIds853[] = { 33, 34, 490, 516, 518, 519, 933 };
int polyIds854[] = {
    33, 34, 184, 185, 189, 190, 281, 490, 516, 518, 519, 933, 944,
};
int polyIds855[] = { 944 };
int polyIds857[] = { 217, 843, 848, 849, 850, 855 };
int polyIds858[] = { 284, 841, 842, 843, 845, 846, 848, 849, 850, 851, 855 };
int polyIds859[] = { 284, 841, 842, 846 };
int polyIds884[] = {
    35, 36, 37, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 281,
    816, 817, 818, 819,
};
int polyIds885[] = { 191, 635, 636, 638, 639, 641, 645, 816, 817, 819 };
int polyIds887[] = { 647, 855 };
int polyIds888[] = { 282, 284, 647, 841, 842, 846, 855 };
int polyIds889[] = { 284, 841, 842, 846 };
int polyIds915[] = {
    534, 535, 536, 537, 538, 631, 632, 633, 634, 635, 636, 637, 638, 639, 640,
    641, 642, 646,
};
int polyIds916[] = { 534, 535, 538, 643, 644, 942 };
int polyIds917[] = { 539, 541, 543, 647, 942 };
int polyIds918[] = {
    282, 283, 284, 539, 541, 543, 615, 616, 647, 841, 842, 844, 846,
};
int polyIds919[] = {
    283, 284, 285, 539, 541, 543, 609, 610, 611, 612, 613, 614, 615, 616, 617,
    618, 619, 658, 659, 660, 841, 842, 844, 846, 847, 852, 853, 854, 941,
};
int polyIds945[] = { 534, 535, 538 };
int polyIds946[] = {
    38, 39, 40, 41, 42, 534, 535, 538, 643, 648, 649, 820, 821, 822, 823, 824,
    825, 826, 828, 833, 834, 835, 836, 837, 942,
};
int polyIds947[] = {
    41, 42, 43, 539, 540, 541, 542, 543, 620, 621, 622, 623, 624, 625, 626, 627,
    628, 629, 630, 650, 651, 652, 653, 654, 655, 827, 828, 829, 830, 831, 832,
    837, 838, 839, 840, 942,
};
int polyIds948[] = { 539, 541, 543, 653 };
int polyIds949[] = { 539, 541, 543 };
int polyIds976[] = { 649 };
int polyIds977[] = { 653 };
int polyIds978[] = { 653 };

AttrCell cells[30 * 34] = {
    {   /* [0] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [2] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [3] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [4] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [5] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [6] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds6,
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
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds31,
    },
    {   /* [32] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds32,
    },
    {   /* [33] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds33,
    },
    {   /* [34] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds34,
    },
    {   /* [35] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [36] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds36,
    },
    {   /* [37] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [38] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [39] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [40] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds61,
    },
    {   /* [62] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds62,
    },
    {   /* [63] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds63,
    },
    {   /* [64] */
        /* count_0x00   */ 19,
        /* polyIds_0x04 */ polyIds64,
    },
    {   /* [65] */
        /* count_0x00   */ 10,
        /* polyIds_0x04 */ polyIds65,
    },
    {   /* [66] */
        /* count_0x00   */ 29,
        /* polyIds_0x04 */ polyIds66,
    },
    {   /* [67] */
        /* count_0x00   */ 5,
        /* polyIds_0x04 */ polyIds67,
    },
    {   /* [68] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds68,
    },
    {   /* [69] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [70] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [71] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [72] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [73] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [74] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [75] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [76] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [77] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds94,
    },
    {   /* [95] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [96] */
        /* count_0x00   */ 5,
        /* polyIds_0x04 */ polyIds96,
    },
    {   /* [97] */
        /* count_0x00   */ 40,
        /* polyIds_0x04 */ polyIds97,
    },
    {   /* [98] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds98,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [105] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [106] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [107] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [108] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [109] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [110] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [111] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [112] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [113] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds124,
    },
    {   /* [125] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds125,
    },
    {   /* [126] */
        /* count_0x00   */ 19,
        /* polyIds_0x04 */ polyIds126,
    },
    {   /* [127] */
        /* count_0x00   */ 33,
        /* polyIds_0x04 */ polyIds127,
    },
    {   /* [128] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds128,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [144] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [145] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [146] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [147] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [148] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [149] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [150] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [151] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [152] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [153] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [154] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds154,
    },
    {   /* [155] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds155,
    },
    {   /* [156] */
        /* count_0x00   */ 26,
        /* polyIds_0x04 */ polyIds156,
    },
    {   /* [157] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds157,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [178] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [179] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [180] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [181] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [182] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [183] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [184] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds184,
    },
    {   /* [185] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds185,
    },
    {   /* [186] */
        /* count_0x00   */ 8,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [214] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds214,
    },
    {   /* [215] */
        /* count_0x00   */ 7,
        /* polyIds_0x04 */ polyIds215,
    },
    {   /* [216] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds216,
    },
    {   /* [217] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [218] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [219] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [220] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 20,
        /* polyIds_0x04 */ polyIds244,
    },
    {   /* [245] */
        /* count_0x00   */ 19,
        /* polyIds_0x04 */ polyIds245,
    },
    {   /* [246] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds246,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [254] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 12,
        /* polyIds_0x04 */ polyIds274,
    },
    {   /* [275] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds275,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [287] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [288] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 7,
        /* polyIds_0x04 */ polyIds303,
    },
    {   /* [304] */
        /* count_0x00   */ 30,
        /* polyIds_0x04 */ polyIds304,
    },
    {   /* [305] */
        /* count_0x00   */ 20,
        /* polyIds_0x04 */ polyIds305,
    },
    {   /* [306] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds306,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [322] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds333,
    },
    {   /* [334] */
        /* count_0x00   */ 5,
        /* polyIds_0x04 */ polyIds334,
    },
    {   /* [335] */
        /* count_0x00   */ 9,
        /* polyIds_0x04 */ polyIds335,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [355] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [356] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds363,
    },
    {   /* [364] */
        /* count_0x00   */ 19,
        /* polyIds_0x04 */ polyIds364,
    },
    {   /* [365] */
        /* count_0x00   */ 25,
        /* polyIds_0x04 */ polyIds365,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [389] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [390] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds394,
    },
    {   /* [395] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds395,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [424] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds424,
    },
    {   /* [425] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds425,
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
        /* count_0x00   */ 23,
        /* polyIds_0x04 */ polyIds453,
    },
    {   /* [454] */
        /* count_0x00   */ 13,
        /* polyIds_0x04 */ polyIds454,
    },
    {   /* [455] */
        /* count_0x00   */ 15,
        /* polyIds_0x04 */ polyIds455,
    },
    {   /* [456] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds456,
    },
    {   /* [457] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [458] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [459] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 27,
        /* polyIds_0x04 */ polyIds483,
    },
    {   /* [484] */
        /* count_0x00   */ 17,
        /* polyIds_0x04 */ polyIds484,
    },
    {   /* [485] */
        /* count_0x00   */ 16,
        /* polyIds_0x04 */ polyIds485,
    },
    {   /* [486] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds486,
    },
    {   /* [487] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds487,
    },
    {   /* [488] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds488,
    },
    {   /* [489] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds489,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [493] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [494] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [495] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [496] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [497] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [498] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [499] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 17,
        /* polyIds_0x04 */ polyIds513,
    },
    {   /* [514] */
        /* count_0x00   */ 22,
        /* polyIds_0x04 */ polyIds514,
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
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds517,
    },
    {   /* [518] */
        /* count_0x00   */ 5,
        /* polyIds_0x04 */ polyIds518,
    },
    {   /* [519] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds519,
    },
    {   /* [520] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds520,
    },
    {   /* [521] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds521,
    },
    {   /* [522] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds522,
    },
    {   /* [523] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds523,
    },
    {   /* [524] */
        /* count_0x00   */ 9,
        /* polyIds_0x04 */ polyIds524,
    },
    {   /* [525] */
        /* count_0x00   */ 15,
        /* polyIds_0x04 */ polyIds525,
    },
    {   /* [526] */
        /* count_0x00   */ 16,
        /* polyIds_0x04 */ polyIds526,
    },
    {   /* [527] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds527,
    },
    {   /* [528] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [529] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [530] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [531] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [532] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [533] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds536,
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
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds550,
    },
    {   /* [551] */
        /* count_0x00   */ 14,
        /* polyIds_0x04 */ polyIds551,
    },
    {   /* [552] */
        /* count_0x00   */ 14,
        /* polyIds_0x04 */ polyIds552,
    },
    {   /* [553] */
        /* count_0x00   */ 5,
        /* polyIds_0x04 */ polyIds553,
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
        /* count_0x00   */ 7,
        /* polyIds_0x04 */ polyIds556,
    },
    {   /* [557] */
        /* count_0x00   */ 9,
        /* polyIds_0x04 */ polyIds557,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [562] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [563] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [564] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [565] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds565,
    },
    {   /* [566] */
        /* count_0x00   */ 22,
        /* polyIds_0x04 */ polyIds566,
    },
    {   /* [567] */
        /* count_0x00   */ 3,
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
        /* count_0x00   */ 7,
        /* polyIds_0x04 */ polyIds587,
    },
    {   /* [588] */
        /* count_0x00   */ 5,
        /* polyIds_0x04 */ polyIds588,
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
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds595,
    },
    {   /* [596] */
        /* count_0x00   */ 22,
        /* polyIds_0x04 */ polyIds596,
    },
    {   /* [597] */
        /* count_0x00   */ 10,
        /* polyIds_0x04 */ polyIds597,
    },
    {   /* [598] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds617,
    },
    {   /* [618] */
        /* count_0x00   */ 17,
        /* polyIds_0x04 */ polyIds618,
    },
    {   /* [619] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds619,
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
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds623,
    },
    {   /* [624] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds624,
    },
    {   /* [625] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds625,
    },
    {   /* [626] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds626,
    },
    {   /* [627] */
        /* count_0x00   */ 27,
        /* polyIds_0x04 */ polyIds627,
    },
    {   /* [628] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds628,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [632] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds646,
    },
    {   /* [647] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds647,
    },
    {   /* [648] */
        /* count_0x00   */ 40,
        /* polyIds_0x04 */ polyIds648,
    },
    {   /* [649] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds649,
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
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds653,
    },
    {   /* [654] */
        /* count_0x00   */ 7,
        /* polyIds_0x04 */ polyIds654,
    },
    {   /* [655] */
        /* count_0x00   */ 25,
        /* polyIds_0x04 */ polyIds655,
    },
    {   /* [656] */
        /* count_0x00   */ 10,
        /* polyIds_0x04 */ polyIds656,
    },
    {   /* [657] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds657,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [666] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds675,
    },
    {   /* [676] */
        /* count_0x00   */ 19,
        /* polyIds_0x04 */ polyIds676,
    },
    {   /* [677] */
        /* count_0x00   */ 11,
        /* polyIds_0x04 */ polyIds677,
    },
    {   /* [678] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds678,
    },
    {   /* [679] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds679,
    },
    {   /* [680] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds680,
    },
    {   /* [681] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds681,
    },
    {   /* [682] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds682,
    },
    {   /* [683] */
        /* count_0x00   */ 14,
        /* polyIds_0x04 */ polyIds683,
    },
    {   /* [684] */
        /* count_0x00   */ 19,
        /* polyIds_0x04 */ polyIds684,
    },
    {   /* [685] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds685,
    },
    {   /* [686] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds686,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [700] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [701] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [702] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [703] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds703,
    },
    {   /* [704] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds704,
    },
    {   /* [705] */
        /* count_0x00   */ 27,
        /* polyIds_0x04 */ polyIds705,
    },
    {   /* [706] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds706,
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
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds709,
    },
    {   /* [710] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds710,
    },
    {   /* [711] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds711,
    },
    {   /* [712] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds712,
    },
    {   /* [713] */
        /* count_0x00   */ 5,
        /* polyIds_0x04 */ polyIds713,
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
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds732,
    },
    {   /* [733] */
        /* count_0x00   */ 32,
        /* polyIds_0x04 */ polyIds733,
    },
    {   /* [734] */
        /* count_0x00   */ 17,
        /* polyIds_0x04 */ polyIds734,
    },
    {   /* [735] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds735,
    },
    {   /* [736] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds736,
    },
    {   /* [737] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [738] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [739] */
        /* count_0x00   */ 5,
        /* polyIds_0x04 */ polyIds739,
    },
    {   /* [740] */
        /* count_0x00   */ 8,
        /* polyIds_0x04 */ polyIds740,
    },
    {   /* [741] */
        /* count_0x00   */ 21,
        /* polyIds_0x04 */ polyIds741,
    },
    {   /* [742] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds742,
    },
    {   /* [743] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds743,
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
        /* count_0x00   */ 29,
        /* polyIds_0x04 */ polyIds762,
    },
    {   /* [763] */
        /* count_0x00   */ 9,
        /* polyIds_0x04 */ polyIds763,
    },
    {   /* [764] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds764,
    },
    {   /* [765] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds765,
    },
    {   /* [766] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds766,
    },
    {   /* [767] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds767,
    },
    {   /* [768] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds768,
    },
    {   /* [769] */
        /* count_0x00   */ 10,
        /* polyIds_0x04 */ polyIds769,
    },
    {   /* [770] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds770,
    },
    {   /* [771] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds771,
    },
    {   /* [772] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [773] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [774] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [775] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds792,
    },
    {   /* [793] */
        /* count_0x00   */ 27,
        /* polyIds_0x04 */ polyIds793,
    },
    {   /* [794] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds794,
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
        /* count_0x00   */ 16,
        /* polyIds_0x04 */ polyIds797,
    },
    {   /* [798] */
        /* count_0x00   */ 7,
        /* polyIds_0x04 */ polyIds798,
    },
    {   /* [799] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds799,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [803] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [804] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [805] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [806] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [807] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [808] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [809] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 11,
        /* polyIds_0x04 */ polyIds823,
    },
    {   /* [824] */
        /* count_0x00   */ 7,
        /* polyIds_0x04 */ polyIds824,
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
        /* count_0x00   */ 19,
        /* polyIds_0x04 */ polyIds827,
    },
    {   /* [828] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds828,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [837] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [838] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [839] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [840] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [841] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [842] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [843] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [844] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 7,
        /* polyIds_0x04 */ polyIds853,
    },
    {   /* [854] */
        /* count_0x00   */ 13,
        /* polyIds_0x04 */ polyIds854,
    },
    {   /* [855] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds855,
    },
    {   /* [856] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [857] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds857,
    },
    {   /* [858] */
        /* count_0x00   */ 11,
        /* polyIds_0x04 */ polyIds858,
    },
    {   /* [859] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds859,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [871] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [872] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [873] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [874] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [875] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [876] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [877] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [878] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 20,
        /* polyIds_0x04 */ polyIds884,
    },
    {   /* [885] */
        /* count_0x00   */ 10,
        /* polyIds_0x04 */ polyIds885,
    },
    {   /* [886] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [887] */
        /* count_0x00   */ 2,
        /* polyIds_0x04 */ polyIds887,
    },
    {   /* [888] */
        /* count_0x00   */ 7,
        /* polyIds_0x04 */ polyIds888,
    },
    {   /* [889] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds889,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [909] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [910] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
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
        /* count_0x00   */ 18,
        /* polyIds_0x04 */ polyIds915,
    },
    {   /* [916] */
        /* count_0x00   */ 6,
        /* polyIds_0x04 */ polyIds916,
    },
    {   /* [917] */
        /* count_0x00   */ 5,
        /* polyIds_0x04 */ polyIds917,
    },
    {   /* [918] */
        /* count_0x00   */ 13,
        /* polyIds_0x04 */ polyIds918,
    },
    {   /* [919] */
        /* count_0x00   */ 29,
        /* polyIds_0x04 */ polyIds919,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [944] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [945] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds945,
    },
    {   /* [946] */
        /* count_0x00   */ 25,
        /* polyIds_0x04 */ polyIds946,
    },
    {   /* [947] */
        /* count_0x00   */ 36,
        /* polyIds_0x04 */ polyIds947,
    },
    {   /* [948] */
        /* count_0x00   */ 4,
        /* polyIds_0x04 */ polyIds948,
    },
    {   /* [949] */
        /* count_0x00   */ 3,
        /* polyIds_0x04 */ polyIds949,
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
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds976,
    },
    {   /* [977] */
        /* count_0x00   */ 1,
        /* polyIds_0x04 */ polyIds977,
    },
    {   /* [978] */
        /* count_0x00   */ 1,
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
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1012] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1013] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1014] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1015] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1016] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1017] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1018] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
    {   /* [1019] */
        /* count_0x00   */ 0,
        /* polyIds_0x04 */ empty,
    },
};

AttrVertex verts[] = {
    {   /* [0] */
        /* x, y, z */  1679.9724f,                  50.0f, 2734.8801f,
    },
    {   /* [1] */
        /* x, y, z */  1683.7739f,                  50.0f, 2725.5225f,
    },
    {   /* [2] */
        /* x, y, z */  1688.2152f,                  50.0f,   2714.59f,
    },
    {   /* [3] */
        /* x, y, z */  1692.0166f,                  50.0f,  2705.233f,
    },
    {   /* [4] */
        /* x, y, z */  840.14813f,                  50.0f, 2393.8628f,
    },
    {   /* [5] */
        /* x, y, z */  843.93414f,                  50.0f,  2384.499f,
    },
    {   /* [6] */
        /* x, y, z */    852.143f,                  50.0f, 2364.1958f,
    },
    {   /* [7] */
        /* x, y, z */   980.0499f,                  51.0f, 2450.6711f,
    },
    {   /* [8] */
        /* x, y, z */    983.862f,                  51.0f, 2441.3179f,
    },
    {   /* [9] */
        /* x, y, z */   988.3156f,                  51.0f, 2430.3906f,
    },
    {   /* [10] */
        /* x, y, z */  992.12756f,                  51.0f, 2421.0376f,
    },
    {   /* [11] */
        /* x, y, z */  1120.0337f,                  53.0f, 2507.5127f,
    },
    {   /* [12] */
        /* x, y, z */  1123.8414f,                  53.0f, 2498.1577f,
    },
    {   /* [13] */
        /* x, y, z */  1128.2899f,                  53.0f, 2487.2283f,
    },
    {   /* [14] */
        /* x, y, z */  1132.0975f,                  53.0f, 2477.8735f,
    },
    {   /* [15] */
        /* x, y, z */  1260.0236f,                  55.0f, 2564.3567f,
    },
    {   /* [16] */
        /* x, y, z */  1263.8282f,                  55.0f, 2555.0005f,
    },
    {   /* [17] */
        /* x, y, z */  1268.2734f,                  55.0f, 2544.0696f,
    },
    {   /* [18] */
        /* x, y, z */   1272.078f,                  55.0f, 2534.7136f,
    },
    {   /* [19] */
        /* x, y, z */  1400.0015f,                  53.0f, 2621.1958f,
    },
    {   /* [20] */
        /* x, y, z */   1403.807f,                  53.0f, 2611.8398f,
    },
    {   /* [21] */
        /* x, y, z */   1408.253f,                  53.0f, 2600.9094f,
    },
    {   /* [22] */
        /* x, y, z */  1412.0585f,                  53.0f, 2591.5537f,
    },
    {   /* [23] */
        /* x, y, z */  1539.9752f,                  51.0f, 2678.0332f,
    },
    {   /* [24] */
        /* x, y, z */  1543.7894f,                  51.0f, 2668.6807f,
    },
    {   /* [25] */
        /* x, y, z */  1548.2456f,                  51.0f, 2657.7544f,
    },
    {   /* [26] */
        /* x, y, z */  1552.0598f,                  51.0f, 2648.4023f,
    },
    {   /* [27] */
        /* x, y, z */  1014.0652f,                  1.25f,  790.7193f,
    },
    {   /* [28] */
        /* x, y, z */  988.33276f,                  1.25f, 781.29675f,
    },
    {   /* [29] */
        /* x, y, z */  1178.2292f,                   0.0f,   545.852f,
    },
    {   /* [30] */
        /* x, y, z */  1153.1515f,                   0.0f,  535.0058f,
    },
    {   /* [31] */
        /* x, y, z */  208.50578f,                   0.0f, 235.15144f,
    },
    {   /* [32] */
        /* x, y, z */  205.44398f,                   0.0f, 256.93732f,
    },
    {   /* [33] */
        /* x, y, z */   662.4418f,                   0.0f, 478.96088f,
    },
    {   /* [34] */
        /* x, y, z */   669.7294f,                   0.0f, 480.24588f,
    },
    {   /* [35] */
        /* x, y, z */  990.45776f,                   0.0f,  24.90741f,
    },
    {   /* [36] */
        /* x, y, z */   952.8578f,                   0.0f,  24.90741f,
    },
    {   /* [37] */
        /* x, y, z */  1311.6061f,                   0.0f, 330.42017f,
    },
    {   /* [38] */
        /* x, y, z */  1158.6346f,                   0.0f,  781.3122f,
    },
    {   /* [39] */
        /* x, y, z */  1165.7361f,                   0.0f, 771.88837f,
    },
    {   /* [40] */
        /* x, y, z */   935.3606f,                   0.0f, 1613.7548f,
    },
    {   /* [41] */
        /* x, y, z */   935.3606f,                   0.0f, 1601.9547f,
    },
    {   /* [42] */
        /* x, y, z */   748.9963f,                   0.0f, 1666.6115f,
    },
    {   /* [43] */
        /* x, y, z */   780.2768f,                   0.0f, 1669.3481f,
    },
    {   /* [44] */
        /* x, y, z */   747.1864f,                   0.0f, 1927.3683f,
    },
    {   /* [45] */
        /* x, y, z */  780.58636f,                   0.0f, 1927.3683f,
    },
    {   /* [46] */
        /* x, y, z */  2884.7825f,                   0.0f, 3281.2207f,
    },
    {   /* [47] */
        /* x, y, z */    2912.49f,                   0.0f, 3262.5334f,
    },
    {   /* [48] */
        /* x, y, z */   2774.365f,                   0.0f, 3214.0469f,
    },
    {   /* [49] */
        /* x, y, z */  2790.8547f,                   0.0f,   3235.93f,
    },
    {   /* [50] */
        /* x, y, z */  2789.0852f,    1.7958637e-9f, 3199.4307f,
    },
    {   /* [51] */
        /* x, y, z */  2808.4602f,    1.7958637e-9f,  3218.805f,
    },
    {   /* [52] */
        /* x, y, z */  2774.4739f,                   0.0f, 3355.5986f,
    },
    {   /* [53] */
        /* x, y, z */   2794.717f,                   0.0f, 3341.9758f,
    },
    {   /* [54] */
        /* x, y, z */   2663.487f,                   0.0f,  3328.109f,
    },
    {   /* [55] */
        /* x, y, z */  2649.0376f,                   0.0f,  3304.805f,
    },
    {   /* [56] */
        /* x, y, z */  2342.6226f,                   0.0f, 3463.2786f,
    },
    {   /* [57] */
        /* x, y, z */  2329.1384f,                   0.0f, 3471.7046f,
    },
    {   /* [58] */
        /* x, y, z */  2127.2185f,                   0.0f,  3808.257f,
    },
    {   /* [59] */
        /* x, y, z */   2135.759f,                   0.0f, 3800.2937f,
    },
    {   /* [60] */
        /* x, y, z */  2267.0986f,                   0.0f, 4324.6665f,
    },
    {   /* [61] */
        /* x, y, z */  2251.6033f,                   0.0f,  4301.344f,
    },
    {   /* [62] */
        /* x, y, z */   2358.672f,                   0.0f,  4462.567f,
    },
    {   /* [63] */
        /* x, y, z */  2742.7427f,                   0.0f,  4936.037f,
    },
    {   /* [64] */
        /* x, y, z */  2756.7534f,                   0.0f,  4926.587f,
    },
    {   /* [65] */
        /* x, y, z */  2942.6035f,                   0.0f,   4548.08f,
    },
    {   /* [66] */
        /* x, y, z */   2928.288f,                   0.0f,  4526.857f,
    },
    {   /* [67] */
        /* x, y, z */  2892.8462f,                   0.0f, 4633.3984f,
    },
    {   /* [68] */
        /* x, y, z */  2924.4639f,                   0.0f,  4612.865f,
    },
    {   /* [69] */
        /* x, y, z */    2626.89f,                   0.0f, 4003.6687f,
    },
    {   /* [70] */
        /* x, y, z */  2591.4634f,                   0.0f, 4016.5627f,
    },
    {   /* [71] */
        /* x, y, z */  2570.1616f,                   0.0f, 4082.1167f,
    },
    {   /* [72] */
        /* x, y, z */  2585.8188f,                   0.0f,  4105.329f,
    },
    {   /* [73] */
        /* x, y, z */  3568.7522f,                   0.0f, 3486.2847f,
    },
    {   /* [74] */
        /* x, y, z */  3596.7522f,                   0.0f, 3486.2847f,
    },
    {   /* [75] */
        /* x, y, z */  3585.8008f,                   0.0f, 3352.4358f,
    },
    {   /* [76] */
        /* x, y, z */  3559.3264f,                   0.0f, 3361.5513f,
    },
    {   /* [77] */
        /* x, y, z */  3635.0615f,                   0.0f, 3402.4124f,
    },
    {   /* [78] */
        /* x, y, z */  3993.7246f,                   0.0f,  3427.327f,
    },
    {   /* [79] */
        /* x, y, z */   3979.392f,                   0.0f, 3436.2827f,
    },
    {   /* [80] */
        /* x, y, z */  3607.1086f,                   0.0f,   3130.62f,
    },
    {   /* [81] */
        /* x, y, z */  3597.1016f,                   0.0f, 3136.8733f,
    },
    {   /* [82] */
        /* x, y, z */  4208.4443f,                   0.0f, 3031.8213f,
    },
    {   /* [83] */
        /* x, y, z */  4193.5215f,                   0.0f, 3008.8418f,
    },
    {   /* [84] */
        /* x, y, z */  4000.1743f,                   0.0f, 2839.6506f,
    },
    {   /* [85] */
        /* x, y, z */  4021.7002f,   4.6877613e-10f, 2853.1091f,
    },
    {   /* [86] */
        /* x, y, z */  4008.7039f,                   0.0f, 2853.2578f,
    },
    {   /* [87] */
        /* x, y, z */   4135.017f,                   0.0f,  3046.613f,
    },
    {   /* [88] */
        /* x, y, z */   4157.685f,    5.234663e-10f, 3072.7815f,
    },
    {   /* [89] */
        /* x, y, z */  4148.5474f,                   0.0f, 3070.4976f,
    },
    {   /* [90] */
        /* x, y, z */  4180.5825f,    4.885857e-10f, 3057.6868f,
    },
    {   /* [91] */
        /* x, y, z */   4182.604f,                   0.0f, 3048.6013f,
    },
    {   /* [92] */
        /* x, y, z */  4169.0254f,                   0.0f,   3024.75f,
    },
    {   /* [93] */
        /* x, y, z */  3863.0686f,                   0.0f, 3216.3022f,
    },
    {   /* [94] */
        /* x, y, z */  3882.2444f,                   0.0f, 3248.9207f,
    },
    {   /* [95] */
        /* x, y, z */  3867.9163f,                   0.0f, 3257.8813f,
    },
    {   /* [96] */
        /* x, y, z */  3861.0562f,                   0.0f, 3256.1362f,
    },
    {   /* [97] */
        /* x, y, z */  3848.7349f,                   0.0f, 3225.2559f,
    },
    {   /* [98] */
        /* x, y, z */  3847.4712f,                   0.0f, 3232.2886f,
    },
    {   /* [99] */
        /* x, y, z */  3596.7522f,                   0.0f, 3433.4155f,
    },
    {   /* [100] */
        /* x, y, z */   3568.755f,                   0.0f, 3451.6033f,
    },
    {   /* [101] */
        /* x, y, z */  3564.5522f,                   0.0f, 3448.1643f,
    },
    {   /* [102] */
        /* x, y, z */   3566.691f,                   0.0f, 3407.4114f,
    },
    {   /* [103] */
        /* x, y, z */  3562.8296f,                   0.0f,  3416.277f,
    },
    {   /* [104] */
        /* x, y, z */  3592.4607f,                   0.0f,  3391.129f,
    },
    {   /* [105] */
        /* x, y, z */  2635.8237f,                   0.0f, 4028.2146f,
    },
    {   /* [106] */
        /* x, y, z */  2603.4417f,                   0.0f, 4049.4734f,
    },
    {   /* [107] */
        /* x, y, z */  2599.5303f,                   0.0f, 4062.3071f,
    },
    {   /* [108] */
        /* x, y, z */  2607.5068f,                   0.0f, 4090.7007f,
    },
    {   /* [109] */
        /* x, y, z */   2617.364f,                   0.0f, 4094.1597f,
    },
    {   /* [110] */
        /* x, y, z */  2653.9722f,                   0.0f, 4072.7544f,
    },
    {   /* [111] */
        /* x, y, z */  2885.4038f,                   0.0f, 4541.5586f,
    },
    {   /* [112] */
        /* x, y, z */  2901.7515f,                   0.0f, 4544.7563f,
    },
    {   /* [113] */
        /* x, y, z */  2850.6592f,                   0.0f, 4564.4966f,
    },
    {   /* [114] */
        /* x, y, z */  2846.5808f,    4.778131e-10f, 4580.4478f,
    },
    {   /* [115] */
        /* x, y, z */  2875.7688f,                   0.0f,  4607.102f,
    },
    {   /* [116] */
        /* x, y, z */  2861.4036f,   4.4327864e-10f,    4603.5f,
    },
    {   /* [117] */
        /* x, y, z */  2906.9585f,                   0.0f,  4585.897f,
    },
    {   /* [118] */
        /* x, y, z */  2909.2998f,                   0.0f,  4570.545f,
    },
    {   /* [119] */
        /* x, y, z */  2240.2952f,                   0.0f, 4342.4746f,
    },
    {   /* [120] */
        /* x, y, z */   2225.106f,                   0.0f, 4318.9473f,
    },
    {   /* [121] */
        /* x, y, z */  2213.8384f,                   0.0f, 4316.7427f,
    },
    {   /* [122] */
        /* x, y, z */  2192.1675f,                   0.0f,  4333.667f,
    },
    {   /* [123] */
        /* x, y, z */  2050.4631f,                   0.0f, 3687.8208f,
    },
    {   /* [124] */
        /* x, y, z */  2070.0261f,                   0.0f, 3720.1882f,
    },
    {   /* [125] */
        /* x, y, z */   2111.612f,                   0.0f, 3645.0483f,
    },
    {   /* [126] */
        /* x, y, z */  2121.8325f,   3.2892725e-10f, 3647.5793f,
    },
    {   /* [127] */
        /* x, y, z */   2131.879f,                   0.0f, 3679.9258f,
    },
    {   /* [128] */
        /* x, y, z */  2136.8308f,   2.2922175e-10f,  3670.793f,
    },
    {   /* [129] */
        /* x, y, z */   2056.635f,                   0.0f, 3683.7449f,
    },
    {   /* [130] */
        /* x, y, z */  2063.6338f,                   0.0f, 3685.4001f,
    },
    {   /* [131] */
        /* x, y, z */   2081.524f,                   0.0f, 3712.6516f,
    },
    {   /* [132] */
        /* x, y, z */  2099.6116f,                   0.0f,  3661.746f,
    },
    {   /* [133] */
        /* x, y, z */  2101.9968f,                   0.0f, 3651.3499f,
    },
    {   /* [134] */
        /* x, y, z */   2117.352f,                   0.0f, 3689.3872f,
    },
    {   /* [135] */
        /* x, y, z */  2125.6836f,                   0.0f, 3683.9749f,
    },
    {   /* [136] */
        /* x, y, z */  2344.8645f,                   0.0f, 3496.8716f,
    },
    {   /* [137] */
        /* x, y, z */  2353.8264f,                   0.0f, 3538.9155f,
    },
    {   /* [138] */
        /* x, y, z */  2343.8074f,     8.40108e-10f, 3536.4268f,
    },
    {   /* [139] */
        /* x, y, z */  2385.4788f,                   0.0f, 3518.6052f,
    },
    {   /* [140] */
        /* x, y, z */  2387.4805f,   6.4163896e-10f,  3508.525f,
    },
    {   /* [141] */
        /* x, y, z */  2358.4058f,                   0.0f, 3488.5374f,
    },
    {   /* [142] */
        /* x, y, z */   742.9764f,                   0.0f, 1813.5027f,
    },
    {   /* [143] */
        /* x, y, z */   737.4882f,                   0.0f, 1835.5026f,
    },
    {   /* [144] */
        /* x, y, z */   784.6788f,   9.794015e-11f,  1834.791f,
    },
    {   /* [145] */
        /* x, y, z */  779.66534f,                   0.0f, 1676.3373f,
    },
    {   /* [146] */
        /* x, y, z */  748.39453f,                   0.0f, 1673.4896f,
    },
    {   /* [147] */
        /* x, y, z */   739.8633f,                   0.0f, 1601.9893f,
    },
    {   /* [148] */
        /* x, y, z */  755.46814f,                   0.0f, 1594.5824f,
    },
    {   /* [149] */
        /* x, y, z */   793.7626f,                   0.0f, 1601.9551f,
    },
    {   /* [150] */
        /* x, y, z */  786.95953f,                   0.0f, 1594.5824f,
    },
    {   /* [151] */
        /* x, y, z */    739.423f,                   0.0f, 1613.7913f,
    },
    {   /* [152] */
        /* x, y, z */  792.04266f,                   0.0f, 1613.7548f,
    },
    {   /* [153] */
        /* x, y, z */  483.99475f,                   0.0f,  1868.036f,
    },
    {   /* [154] */
        /* x, y, z */   522.2878f,                   0.0f, 1884.2904f,
    },
    {   /* [155] */
        /* x, y, z */  719.36554f,                   0.0f, 1296.8441f,
    },
    {   /* [156] */
        /* x, y, z */   713.6352f,                   0.0f,  1299.802f,
    },
    {   /* [157] */
        /* x, y, z */  704.92737f,                   0.0f, 1323.8806f,
    },
    {   /* [158] */
        /* x, y, z */   760.4745f,                   0.0f, 1317.3625f,
    },
    {   /* [159] */
        /* x, y, z */   758.4012f,                   0.0f, 1311.2946f,
    },
    {   /* [160] */
        /* x, y, z */   750.8621f,                   0.0f, 1343.6643f,
    },
    {   /* [161] */
        /* x, y, z */   783.2147f,                   0.0f, 1326.0912f,
    },
    {   /* [162] */
        /* x, y, z */  814.69244f,                   0.0f, 1333.0183f,
    },
    {   /* [163] */
        /* x, y, z */   897.5892f,                   0.0f, 338.04413f,
    },
    {   /* [164] */
        /* x, y, z */  892.64026f,                   0.0f, 359.48026f,
    },
    {   /* [165] */
        /* x, y, z */   917.8865f,                   0.0f, 339.03537f,
    },
    {   /* [166] */
        /* x, y, z */   911.6157f,                   0.0f,  366.4209f,
    },
    {   /* [167] */
        /* x, y, z */   912.1277f,                   0.0f, 363.97922f,
    },
    {   /* [168] */
        /* x, y, z */   952.8515f,                   0.0f, 341.77097f,
    },
    {   /* [169] */
        /* x, y, z */   948.0734f,                   0.0f,  346.0047f,
    },
    {   /* [170] */
        /* x, y, z */   948.6527f,                   0.0f, 372.41174f,
    },
    {   /* [171] */
        /* x, y, z */     953.32f,                   0.0f, 378.82968f,
    },
    {   /* [172] */
        /* x, y, z */   990.4578f,                   0.0f, 353.49106f,
    },
    {   /* [173] */
        /* x, y, z */     990.92f,                   0.0f,  393.8497f,
    },
    {   /* [174] */
        /* x, y, z */    2762.94f,                   0.0f, 4338.0244f,
    },
    {   /* [175] */
        /* x, y, z */   2724.852f,                   0.0f, 4355.1846f,
    },
    {   /* [176] */
        /* x, y, z */   2825.761f,                   0.0f, 3196.0847f,
    },
    {   /* [177] */
        /* x, y, z */   2831.889f,                   0.0f, 3196.5735f,
    },
    {   /* [178] */
        /* x, y, z */   2833.508f,                   0.0f, 3131.7905f,
    },
    {   /* [179] */
        /* x, y, z */  2839.7212f,                   0.0f, 3132.1934f,
    },
    {   /* [180] */
        /* x, y, z */  2853.5828f,                   0.0f, 3159.3142f,
    },
    {   /* [181] */
        /* x, y, z */  2853.4749f,                   0.0f, 3168.0894f,
    },
    {   /* [182] */
        /* x, y, z */  2709.4746f,                   0.0f, 3204.4783f,
    },
    {   /* [183] */
        /* x, y, z */  2694.9492f,                   0.0f, 3210.9453f,
    },
    {   /* [184] */
        /* x, y, z */  2750.2273f,                   0.0f, 3276.0164f,
    },
    {   /* [185] */
        /* x, y, z */  2730.5886f,                   0.0f, 3290.5364f,
    },
    {   /* [186] */
        /* x, y, z */   2720.661f,                   0.0f, 3288.6982f,
    },
    {   /* [187] */
        /* x, y, z */  2440.6558f,                   0.0f, 4702.8115f,
    },
    {   /* [188] */
        /* x, y, z */  2461.7844f,                   0.0f, 4685.3647f,
    },
    {   /* [189] */
        /* x, y, z */    2494.92f,                   0.0f,  4725.746f,
    },
    {   /* [190] */
        /* x, y, z */   2477.235f,                   0.0f, 4746.6772f,
    },
    {   /* [191] */
        /* x, y, z */  2507.7776f,                   0.0f, 4737.8257f,
    },
    {   /* [192] */
        /* x, y, z */  2492.2817f,                   0.0f,  4765.136f,
    },
    {   /* [193] */
        /* x, y, z */   2542.482f,                   0.0f, 4753.7705f,
    },
    {   /* [194] */
        /* x, y, z */   2534.024f,                   0.0f,   4784.01f,
    },
    {   /* [195] */
        /* x, y, z */  2611.1064f,                   0.0f,  4772.386f,
    },
    {   /* [196] */
        /* x, y, z */  2595.7427f,                   0.0f, 4749.7007f,
    },
    {   /* [197] */
        /* x, y, z */  2620.2686f,                   0.0f, 4725.0347f,
    },
    {   /* [198] */
        /* x, y, z */  2606.1345f,                   0.0f, 4734.3086f,
    },
    {   /* [199] */
        /* x, y, z */  2605.2024f,                   0.0f,   4743.31f,
    },
    {   /* [200] */
        /* x, y, z */   2643.621f,                   0.0f,  4758.861f,
    },
    {   /* [201] */
        /* x, y, z */  2629.7766f,                   0.0f, 4768.5576f,
    },
    {   /* [202] */
        /* x, y, z */  2620.6052f,                   0.0f, 4765.9795f,
    },
    {   /* [203] */
        /* x, y, z */  1927.0876f,                   0.0f, 3875.2654f,
    },
    {   /* [204] */
        /* x, y, z */  1901.7601f,                   0.0f, 3885.7227f,
    },
    {   /* [205] */
        /* x, y, z */  1918.3666f,                   0.0f, 3835.2986f,
    },
    {   /* [206] */
        /* x, y, z */  1887.8517f,                   0.0f, 3826.0005f,
    },
    {   /* [207] */
        /* x, y, z */  1936.5814f,                   0.0f, 3800.5864f,
    },
    {   /* [208] */
        /* x, y, z */  1921.0834f,                   0.0f,   3777.98f,
    },
    {   /* [209] */
        /* x, y, z */  1919.0989f,                   0.0f,  3855.779f,
    },
    {   /* [210] */
        /* x, y, z */  1887.2533f,                   0.0f,   3857.65f,
    },
    {   /* [211] */
        /* x, y, z */  1924.5762f,                   0.0f, 3815.9846f,
    },
    {   /* [212] */
        /* x, y, z */  1899.0692f,                   0.0f, 3797.6597f,
    },
    {   /* [213] */
        /* x, y, z */  788.12946f,                   0.0f, 1581.1765f,
    },
    {   /* [214] */
        /* x, y, z */   757.2742f,                   0.0f, 1575.3295f,
    },
    {   /* [215] */
        /* x, y, z */   889.2137f,                   0.0f, 1374.9279f,
    },
    {   /* [216] */
        /* x, y, z */   821.3771f,                   0.0f, 1386.2546f,
    },
    {   /* [217] */
        /* x, y, z */   824.7445f,                   0.0f, 1342.0139f,
    },
    {   /* [218] */
        /* x, y, z */   814.9049f,                   0.0f, 1364.4025f,
    },
    {   /* [219] */
        /* x, y, z */   665.4007f,                   0.0f, 1811.3018f,
    },
    {   /* [220] */
        /* x, y, z */  677.68774f,                   0.0f, 1811.3027f,
    },
    {   /* [221] */
        /* x, y, z */   556.9952f,                   0.0f, 1813.5021f,
    },
    {   /* [222] */
        /* x, y, z */   547.9489f,                   0.0f, 1835.4987f,
    },
    {   /* [223] */
        /* x, y, z */   4081.171f,                   0.0f, 2958.4697f,
    },
    {   /* [224] */
        /* x, y, z */  4087.4224f,                   0.0f, 2968.4868f,
    },
    {   /* [225] */
        /* x, y, z */   4001.585f,                   0.0f, 3126.7107f,
    },
    {   /* [226] */
        /* x, y, z */   3991.644f,                   0.0f, 3133.1272f,
    },
    {   /* [227] */
        /* x, y, z */   3979.878f,                   0.0f,  3040.939f,
    },
    {   /* [228] */
        /* x, y, z */  3973.4204f,                   0.0f, 3031.0613f,
    },
    {   /* [229] */
        /* x, y, z */  3968.2563f,                   0.0f, 3077.4097f,
    },
    {   /* [230] */
        /* x, y, z */  3958.3728f,                   0.0f,  3083.858f,
    },
    {   /* [231] */
        /* x, y, z */  3718.8145f,                   0.0f, 3309.3872f,
    },
    {   /* [232] */
        /* x, y, z */   3708.893f,                   0.0f, 3315.7764f,
    },
    {   /* [233] */
        /* x, y, z */  2712.1555f,                   0.0f,  4233.812f,
    },
    {   /* [234] */
        /* x, y, z */  2673.9343f,                   0.0f,  4250.303f,
    },
    {   /* [235] */
        /* x, y, z */  2757.0574f,                   0.0f, 4424.6846f,
    },
    {   /* [236] */
        /* x, y, z */  2763.1643f,                   0.0f, 4434.7993f,
    },
    {   /* [237] */
        /* x, y, z */  2444.1655f,                   0.0f, 4649.9897f,
    },
    {   /* [238] */
        /* x, y, z */  2534.4634f,                   0.0f,   4592.92f,
    },
    {   /* [239] */
        /* x, y, z */   2520.452f,                   0.0f,  4602.364f,
    },
    {   /* [240] */
        /* x, y, z */   2582.653f,                   0.0f, 4755.1646f,
    },
    {   /* [241] */
        /* x, y, z */  2594.8545f,                   0.0f,  4779.413f,
    },
    {   /* [242] */
        /* x, y, z */  2555.7402f,                   0.0f, 4756.1934f,
    },
    {   /* [243] */
        /* x, y, z */  2555.4087f,                   0.0f,  4786.973f,
    },
    {   /* [244] */
        /* x, y, z */  2523.3796f,                   0.0f, 4747.4478f,
    },
    {   /* [245] */
        /* x, y, z */  2513.1182f,                   0.0f,  4776.379f,
    },
    {   /* [246] */
        /* x, y, z */  2516.2812f,                   0.0f, 4782.9985f,
    },
    {   /* [247] */
        /* x, y, z */   2527.192f,                   0.0f, 4787.0923f,
    },
    {   /* [248] */
        /* x, y, z */   2519.238f,                   0.0f,  4807.602f,
    },
    {   /* [249] */
        /* x, y, z */   2509.754f,                   0.0f,  4800.582f,
    },
    {   /* [250] */
        /* x, y, z */  2301.0327f,                   0.0f,  4505.291f,
    },
    {   /* [251] */
        /* x, y, z */  2307.6406f,                   0.0f, 4515.0664f,
    },
    {   /* [252] */
        /* x, y, z */  2330.1206f,    2.9802323e-9f,  4480.924f,
    },
    {   /* [253] */
        /* x, y, z */  2275.1592f,                   0.0f, 4536.9756f,
    },
    {   /* [254] */
        /* x, y, z */   2268.656f,                   0.0f, 4527.1294f,
    },
    {   /* [255] */
        /* x, y, z */  1885.0033f,                   0.0f, 3816.1777f,
    },
    {   /* [256] */
        /* x, y, z */  1889.3185f,                   0.0f, 3805.1702f,
    },
    {   /* [257] */
        /* x, y, z */  1876.4108f,                   0.0f, 3798.2441f,
    },
    {   /* [258] */
        /* x, y, z */  1871.6783f,                   0.0f, 3809.0923f,
    },
    {   /* [259] */
        /* x, y, z */   990.5862f,                   0.0f, 705.78925f,
    },
    {   /* [260] */
        /* x, y, z */   953.2342f,                   0.0f,  701.0932f,
    },
    {   /* [261] */
        /* x, y, z */   980.6887f,                   0.0f,  755.2518f,
    },
    {   /* [262] */
        /* x, y, z */  945.01416f,                   0.0f,   743.332f,
    },
    {   /* [263] */
        /* x, y, z */  1117.7189f,                   0.0f, 485.98343f,
    },
    {   /* [264] */
        /* x, y, z */  1127.2803f,                   0.0f, 492.91772f,
    },
    {   /* [265] */
        /* x, y, z */  1134.3844f,                   0.0f,  491.6695f,
    },
    {   /* [266] */
        /* x, y, z */  1074.9084f,                   0.0f, 703.45215f,
    },
    {   /* [267] */
        /* x, y, z */  1074.3154f,                   0.0f,  698.8162f,
    },
    {   /* [268] */
        /* x, y, z */  1068.2751f,                   0.0f,  713.2215f,
    },
    {   /* [269] */
        /* x, y, z */  1064.0272f,                   0.0f,  713.9322f,
    },
    {   /* [270] */
        /* x, y, z */  1048.3989f,                   0.0f, 683.92566f,
    },
    {   /* [271] */
        /* x, y, z */  1052.6755f,                   0.0f, 683.15436f,
    },
    {   /* [272] */
        /* x, y, z */   1041.757f,                   0.0f, 693.69574f,
    },
    {   /* [273] */
        /* x, y, z */  1042.5767f,                   0.0f,  698.0452f,
    },
    {   /* [274] */
        /* x, y, z */  1012.2538f,                   0.0f,  656.6823f,
    },
    {   /* [275] */
        /* x, y, z */ 1005.31226f,                   0.0f,  666.2365f,
    },
    {   /* [276] */
        /* x, y, z */  2498.8948f,                  27.0f,  2682.066f,
    },
    {   /* [277] */
        /* x, y, z */  2513.5269f,                  27.0f, 2665.7715f,
    },
    {   /* [278] */
        /* x, y, z */  2506.5781f,                  27.0f, 2673.5098f,
    },
    {   /* [279] */
        /* x, y, z */  2521.2104f,                  27.0f, 2657.2153f,
    },
    {   /* [280] */
        /* x, y, z */   2518.537f,                  26.0f, 2712.5396f,
    },
    {   /* [281] */
        /* x, y, z */  2546.7263f,                  26.0f, 2694.6226f,
    },
    {   /* [282] */
        /* x, y, z */   2470.556f,                  28.0f, 2656.5383f,
    },
    {   /* [283] */
        /* x, y, z */  2480.8445f,                  28.0f, 2637.1436f,
    },
    {   /* [284] */
        /* x, y, z */  2475.9583f,                  28.0f, 2646.3542f,
    },
    {   /* [285] */
        /* x, y, z */  2486.2473f,                  28.0f, 2626.9592f,
    },
    {   /* [286] */
        /* x, y, z */   2439.246f,                  29.0f, 2636.9626f,
    },
    {   /* [287] */
        /* x, y, z */  2447.8235f,                  29.0f, 2616.7544f,
    },
    {   /* [288] */
        /* x, y, z */    2443.75f,                  29.0f, 2626.3516f,
    },
    {   /* [289] */
        /* x, y, z */  2452.3276f,                  29.0f, 2606.1428f,
    },
    {   /* [290] */
        /* x, y, z */  2406.0293f,                  30.0f, 2620.0095f,
    },
    {   /* [291] */
        /* x, y, z */   2410.771f,                  30.0f, 2598.5588f,
    },
    {   /* [292] */
        /* x, y, z */  2408.5193f,                  30.0f, 2608.7456f,
    },
    {   /* [293] */
        /* x, y, z */   2413.261f,                  30.0f, 2587.2947f,
    },
    {   /* [294] */
        /* x, y, z */  2371.7808f,                  31.0f, 2609.5288f,
    },
    {   /* [295] */
        /* x, y, z */  2373.3105f,                  31.0f, 2587.6519f,
    },
    {   /* [296] */
        /* x, y, z */  2372.5837f,                  31.0f, 2598.0415f,
    },
    {   /* [297] */
        /* x, y, z */  2374.1138f,                  31.0f, 2576.1646f,
    },
    {   /* [298] */
        /* x, y, z */  2336.7646f,                  32.0f, 2605.2544f,
    },
    {   /* [299] */
        /* x, y, z */  2334.8494f,                  32.0f, 2583.4243f,
    },
    {   /* [300] */
        /* x, y, z */   2335.759f,                  32.0f, 2593.7917f,
    },
    {   /* [301] */
        /* x, y, z */  2333.8435f,                  32.0f, 2571.9617f,
    },
    {   /* [302] */
        /* x, y, z */  2301.0393f,                  34.0f, 2607.1238f,
    },
    {   /* [303] */
        /* x, y, z */  2297.4827f,                  34.0f, 2585.5083f,
    },
    {   /* [304] */
        /* x, y, z */  2299.1716f,                  34.0f, 2595.7737f,
    },
    {   /* [305] */
        /* x, y, z */   2295.615f,                  34.0f, 2574.1577f,
    },
    {   /* [306] */
        /* x, y, z */   2265.697f,                  35.0f, 2612.0867f,
    },
    {   /* [307] */
        /* x, y, z */     2260.5f,                  35.0f, 2590.8103f,
    },
    {   /* [308] */
        /* x, y, z */  2262.9683f,                  35.0f, 2600.9146f,
    },
    {   /* [309] */
        /* x, y, z */  2257.7712f,                  35.0f, 2579.6382f,
    },
    {   /* [310] */
        /* x, y, z */  2230.5615f,                  36.0f, 2620.1948f,
    },
    {   /* [311] */
        /* x, y, z */  2223.6204f,                  36.0f, 2599.4229f,
    },
    {   /* [312] */
        /* x, y, z */  2226.9167f,                  36.0f, 2609.2876f,
    },
    {   /* [313] */
        /* x, y, z */  2219.9756f,                  36.0f, 2588.5156f,
    },
    {   /* [314] */
        /* x, y, z */  2196.4255f,                  37.0f,  2631.171f,
    },
    {   /* [315] */
        /* x, y, z */  2188.0195f,                  37.0f, 2610.9473f,
    },
    {   /* [316] */
        /* x, y, z */  2192.0115f,                  37.0f, 2620.5515f,
    },
    {   /* [317] */
        /* x, y, z */  2183.6052f,                  37.0f, 2600.3284f,
    },
    {   /* [318] */
        /* x, y, z */  1955.0516f,                  43.0f, 2733.5112f,
    },
    {   /* [319] */
        /* x, y, z */  1946.8387f,                  43.0f, 2713.2068f,
    },
    {   /* [320] */
        /* x, y, z */  1942.5259f,                  43.0f, 2702.5447f,
    },
    {   /* [321] */
        /* x, y, z */  1950.7389f,                  43.0f,  2722.849f,
    },
    {   /* [322] */
        /* x, y, z */  1920.3477f,                  44.0f,  2747.821f,
    },
    {   /* [323] */
        /* x, y, z */   1914.575f,                  44.0f,  2726.694f,
    },
    {   /* [324] */
        /* x, y, z */  1917.3163f,                  44.0f, 2736.7268f,
    },
    {   /* [325] */
        /* x, y, z */  1911.5436f,                  44.0f,    2715.6f,
    },
    {   /* [326] */
        /* x, y, z */  1879.3461f,                  45.0f,  2756.965f,
    },
    {   /* [327] */
        /* x, y, z */  1877.1406f,                  45.0f, 2735.1719f,
    },
    {   /* [328] */
        /* x, y, z */  1878.1881f,                  45.0f, 2745.5212f,
    },
    {   /* [329] */
        /* x, y, z */  1875.9828f,                  45.0f, 2723.7283f,
    },
    {   /* [330] */
        /* x, y, z */  1838.9321f,                  46.0f, 2760.6482f,
    },
    {   /* [331] */
        /* x, y, z */  1838.9696f,                  46.0f, 2738.7449f,
    },
    {   /* [332] */
        /* x, y, z */  1838.9517f,                  46.0f, 2749.1467f,
    },
    {   /* [333] */
        /* x, y, z */  1838.9891f,                  46.0f, 2727.2432f,
    },
    {   /* [334] */
        /* x, y, z */   1799.099f,                  47.0f, 2759.5022f,
    },
    {   /* [335] */
        /* x, y, z */  1800.7153f,                  47.0f, 2737.6467f,
    },
    {   /* [336] */
        /* x, y, z */  1799.9478f,                  47.0f,  2748.026f,
    },
    {   /* [337] */
        /* x, y, z */  1801.5641f,                  47.0f, 2726.1702f,
    },
    {   /* [338] */
        /* x, y, z */  1759.2205f,                  48.0f, 2755.8354f,
    },
    {   /* [339] */
        /* x, y, z */   1763.532f,                  48.0f,  2734.347f,
    },
    {   /* [340] */
        /* x, y, z */  1761.4843f,                  48.0f, 2744.5518f,
    },
    {   /* [341] */
        /* x, y, z */   1765.796f,                  48.0f,  2723.063f,
    },
    {   /* [342] */
        /* x, y, z */  1721.3756f,                  49.0f, 2748.6682f,
    },
    {   /* [343] */
        /* x, y, z */  1728.2313f,                  49.0f,  2727.853f,
    },
    {   /* [344] */
        /* x, y, z */  1724.9756f,                  49.0f, 2737.7383f,
    },
    {   /* [345] */
        /* x, y, z */  1731.8314f,                  49.0f, 2716.9226f,
    },
    {   /* [346] */
        /* x, y, z */  780.58636f,                  16.0f, 2360.2153f,
    },
    {   /* [347] */
        /* x, y, z */  780.56165f,                  19.0f, 2437.3718f,
    },
    {   /* [348] */
        /* x, y, z */  755.82263f,                  22.0f, 2529.3628f,
    },
    {   /* [349] */
        /* x, y, z */   691.6895f,                  25.0f, 2597.9937f,
    },
    {   /* [350] */
        /* x, y, z */   598.3898f,                  28.0f, 2617.4292f,
    },
    {   /* [351] */
        /* x, y, z */  508.74103f,                  30.0f, 2578.1523f,
    },
    {   /* [352] */
        /* x, y, z */   461.4693f,                  33.0f, 2498.1433f,
    },
    {   /* [353] */
        /* x, y, z */   468.2663f,                  36.0f, 2404.0417f,
    },
    {   /* [354] */
        /* x, y, z */  530.70306f,                  39.0f, 2328.1794f,
    },
    {   /* [355] */
        /* x, y, z */  619.81177f,                  42.0f, 2302.7703f,
    },
    {   /* [356] */
        /* x, y, z */  703.69617f,                  44.0f, 2317.0454f,
    },
    {   /* [357] */
        /* x, y, z */  782.25525f,                  47.0f, 2336.8691f,
    },
    {   /* [358] */
        /* x, y, z */   758.6864f,                  16.0f, 2360.2153f,
    },
    {   /* [359] */
        /* x, y, z */   758.6616f,                  19.0f, 2437.3716f,
    },
    {   /* [360] */
        /* x, y, z */   738.4749f,                  22.0f, 2518.2168f,
    },
    {   /* [361] */
        /* x, y, z */  682.43427f,                  25.0f, 2578.1458f,
    },
    {   /* [362] */
        /* x, y, z */   601.4377f,                  28.0f, 2595.7424f,
    },
    {   /* [363] */
        /* x, y, z */  524.22656f,                  30.0f, 2562.6667f,
    },
    {   /* [364] */
        /* x, y, z */   482.9672f,                  33.0f, 2493.9648f,
    },
    {   /* [365] */
        /* x, y, z */   488.5718f,                  36.0f, 2412.2456f,
    },
    {   /* [366] */
        /* x, y, z */   540.6456f,                  39.0f, 2347.6924f,
    },
    {   /* [367] */
        /* x, y, z */   619.8118f,                  42.0f, 2324.6704f,
    },
    {   /* [368] */
        /* x, y, z */  698.39813f,                  44.0f,  2338.295f,
    },
    {   /* [369] */
        /* x, y, z */   774.4068f,                  47.0f,  2357.315f,
    },
    {   /* [370] */
        /* x, y, z */  769.08636f,                  16.0f, 2360.2153f,
    },
    {   /* [371] */
        /* x, y, z */  769.06165f,                  19.0f, 2437.3718f,
    },
    {   /* [372] */
        /* x, y, z */  746.07007f,                  22.0f, 2523.2686f,
    },
    {   /* [373] */
        /* x, y, z */   686.8294f,                  25.0f,  2587.571f,
    },
    {   /* [374] */
        /* x, y, z */   599.9903f,                  28.0f, 2606.0408f,
    },
    {   /* [375] */
        /* x, y, z */   516.8728f,                  30.0f, 2570.0208f,
    },
    {   /* [376] */
        /* x, y, z */   472.7582f,                  33.0f, 2495.9492f,
    },
    {   /* [377] */
        /* x, y, z */   478.9287f,                  36.0f, 2408.3496f,
    },
    {   /* [378] */
        /* x, y, z */   535.9243f,                  39.0f, 2338.4258f,
    },
    {   /* [379] */
        /* x, y, z */  619.81165f,                  42.0f, 2314.2698f,
    },
    {   /* [380] */
        /* x, y, z */   700.9139f,                  44.0f, 2328.2036f,
    },
    {   /* [381] */
        /* x, y, z */   778.1341f,                  47.0f, 2347.6057f,
    },
    {   /* [382] */
        /* x, y, z */   747.1864f,                  16.0f, 2360.2153f,
    },
    {   /* [383] */
        /* x, y, z */  747.12665f,                  19.0f, 2437.2014f,
    },
    {   /* [384] */
        /* x, y, z */   726.3498f,                  22.0f, 2510.6687f,
    },
    {   /* [385] */
        /* x, y, z */   676.4262f,                  25.0f, 2565.2737f,
    },
    {   /* [386] */
        /* x, y, z */  603.42084f,                  28.0f, 2581.6755f,
    },
    {   /* [387] */
        /* x, y, z */  534.45856f,                  30.0f,  2552.645f,
    },
    {   /* [388] */
        /* x, y, z */   496.7761f,                  33.0f, 2491.3506f,
    },
    {   /* [389] */
        /* x, y, z */   501.6834f,                  36.0f, 2417.5483f,
    },
    {   /* [390] */
        /* x, y, z */    547.091f,                  39.0f,  2360.464f,
    },
    {   /* [391] */
        /* x, y, z */   619.8116f,                  42.0f, 2336.1702f,
    },
    {   /* [392] */
        /* x, y, z */   695.6157f,                  44.0f, 2349.4534f,
    },
    {   /* [393] */
        /* x, y, z */   770.2859f,                  47.0f,  2368.051f,
    },
    {   /* [394] */
        /* x, y, z */   830.4806f,                   0.0f, 344.82416f,
    },
    {   /* [395] */
        /* x, y, z */   833.0313f,                   0.0f, 322.96643f,
    },
    {   /* [396] */
        /* x, y, z */  696.01306f,                   0.0f, 331.18335f,
    },
    {   /* [397] */
        /* x, y, z */   688.6775f,                   0.0f, 330.07166f,
    },
    {   /* [398] */
        /* x, y, z */   686.3637f,                   0.0f, 324.52618f,
    },
    {   /* [399] */
        /* x, y, z */   3211.085f,                   0.0f, 3686.5552f,
    },
    {   /* [400] */
        /* x, y, z */  1003.1724f,                   0.4f, 815.17456f,
    },
    {   /* [401] */
        /* x, y, z */   977.2574f,                   0.4f,  806.2482f,
    },
    {   /* [402] */
        /* x, y, z */  3859.7625f,                   0.0f, 2801.5276f,
    },
    {   /* [403] */
        /* x, y, z */  3855.5652f,                   0.0f, 2941.8586f,
    },
    {   /* [404] */
        /* x, y, z */  3789.8826f,                   0.0f, 2853.5115f,
    },
    {   /* [405] */
        /* x, y, z */  3789.8826f,                   0.0f, 2853.5115f,
    },
    {   /* [406] */
        /* x, y, z */  2020.2487f,                   0.0f, 4018.4434f,
    },
    {   /* [407] */
        /* x, y, z */  1980.6752f,                   0.0f, 3957.5059f,
    },
    {   /* [408] */
        /* x, y, z */  2020.2487f,                   0.0f, 4018.4434f,
    },
    {   /* [409] */
        /* x, y, z */  1997.6176f,                   0.0f, 4034.2737f,
    },
    {   /* [410] */
        /* x, y, z */  680.08044f,                0.0125f, 1617.5007f,
    },
    {   /* [411] */
        /* x, y, z */  700.07263f,                   0.0f, 1613.7534f,
    },
    {   /* [412] */
        /* x, y, z */   848.0947f,                  50.0f, 2374.2085f,
    },
    {   /* [413] */
        /* x, y, z */  1168.5946f,                   0.0f,   435.891f,
    },
    {   /* [414] */
        /* x, y, z */  2184.8591f,                   0.0f,  4345.915f,
    },
    {   /* [415] */
        /* x, y, z */   2086.593f,                   0.0f, 4180.4326f,
    },
    {   /* [416] */
        /* x, y, z */  1950.6727f,                   0.0f,    4268.7f,
    },
    {   /* [417] */
        /* x, y, z */  1008.1813f,                   1.0f,  803.1805f,
    },
    {   /* [418] */
        /* x, y, z */   982.5897f,                   1.0f, 793.45966f,
    },
    {   /* [419] */
        /* x, y, z */   994.6707f,                   1.0f, 769.59985f,
    },
    {   /* [420] */
        /* x, y, z */ 1020.24335f,                   1.0f,  779.2559f,
    },
    {   /* [421] */
        /* x, y, z */   998.7735f,                   0.0f, 827.26044f,
    },
    {   /* [422] */
        /* x, y, z */   972.7884f,                   0.0f, 818.52594f,
    },
    {   /* [423] */
        /* x, y, z */  1010.0269f,                   0.0f, 746.06573f,
    },
    {   /* [424] */
        /* x, y, z */   1033.157f,                   0.0f,  759.3569f,
    },
    {   /* [425] */
        /* x, y, z */  1001.8826f,                   0.4f, 757.75616f,
    },
    {   /* [426] */
        /* x, y, z */  1026.4279f,                   0.4f, 768.93054f,
    },
    {   /* [427] */
        /* x, y, z */  4097.5405f,                   0.0f, 3107.5188f,
    },
    {   /* [428] */
        /* x, y, z */  3823.6917f,                   0.0f, 3283.3682f,
    },
    {   /* [429] */
        /* x, y, z */  3640.5493f,                   0.0f, 3401.7595f,
    },
    {   /* [430] */
        /* x, y, z */   847.2231f,                   0.0f,  1156.185f,
    },
    {   /* [431] */
        /* x, y, z */   877.8983f,                   0.0f,  1071.908f,
    },
    {   /* [432] */
        /* x, y, z */   1210.329f,                   0.0f, 690.02997f,
    },
    {   /* [433] */
        /* x, y, z */  1007.5629f,                   0.0f,  548.2542f,
    },
    {   /* [434] */
        /* x, y, z */  1217.0972f,                   0.0f,  680.3641f,
    },
    {   /* [435] */
        /* x, y, z */ 1014.33105f,                   0.0f,  538.5882f,
    },
    {   /* [436] */
        /* x, y, z */  1131.3875f,                   0.0f,  620.3494f,
    },
    {   /* [437] */
        /* x, y, z */  1124.7542f,                   0.0f,  630.1099f,
    },
    {   /* [438] */
        /* x, y, z */  1136.7599f,                   0.0f,  551.2807f,
    },
    {   /* [439] */
        /* x, y, z */  1096.7615f,                   0.0f,  610.7116f,
    },
    {   /* [440] */
        /* x, y, z */  1096.7615f,                   0.0f,  610.7116f,
    },
    {   /* [441] */
        /* x, y, z */  1091.8586f,                   0.0f, 607.27856f,
    },
    {   /* [442] */
        /* x, y, z */  1098.4849f,                   0.0f,  597.4685f,
    },
    {   /* [443] */
        /* x, y, z */  2875.4321f,                   0.0f, 3130.3188f,
    },
    {   /* [444] */
        /* x, y, z */  2853.5042f,                   0.0f, 3113.8892f,
    },
    {   /* [445] */
        /* x, y, z */  4197.5117f,    4.286118e-10f, 3085.8623f,
    },
    {   /* [446] */
        /* x, y, z */  4173.9883f,   4.6132217e-10f, 3099.9146f,
    },
    {   /* [447] */
        /* x, y, z */    2600.37f,                  19.0f, 2838.5515f,
    },
    {   /* [448] */
        /* x, y, z */  2628.5693f,                  19.0f,   2820.65f,
    },
    {   /* [449] */
        /* x, y, z */  2642.8396f,                  15.0f, 2903.9487f,
    },
    {   /* [450] */
        /* x, y, z */   786.6788f,                   0.0f, 2007.3683f,
    },
    {   /* [451] */
        /* x, y, z */   741.0788f,                   0.0f, 2007.3683f,
    },
    {   /* [452] */
        /* x, y, z */   743.0788f,                   0.0f, 1907.3826f,
    },
    {   /* [453] */
        /* x, y, z */  2570.0127f,                   0.0f,  4756.924f,
    },
    {   /* [454] */
        /* x, y, z */  2576.2207f,                   0.0f,  4786.391f,
    },
    {   /* [455] */
        /* x, y, z */   786.6788f,                   0.0f, 1927.3478f,
    },
    {   /* [456] */
        /* x, y, z */   741.0788f,                   0.0f, 1927.3478f,
    },
    {   /* [457] */
        /* x, y, z */  2670.6877f,                  15.0f, 2885.5068f,
    },
    {   /* [458] */
        /* x, y, z */  780.58636f,              9.998831f, 2143.7603f,
    },
    {   /* [459] */
        /* x, y, z */   758.6864f,             10.002485f, 2143.8591f,
    },
    {   /* [460] */
        /* x, y, z */  769.08636f,              10.00075f,  2143.812f,
    },
    {   /* [461] */
        /* x, y, z */   747.1864f,             10.004404f,  2143.911f,
    },
    {   /* [462] */
        /* x, y, z */  2942.4526f,                   0.0f, 3404.3833f,
    },
    {   /* [463] */
        /* x, y, z */  2960.6917f,                   0.0f,  3392.081f,
    },
    {   /* [464] */
        /* x, y, z */  3135.6821f,                   0.0f,   3700.15f,
    },
    {   /* [465] */
        /* x, y, z */   3164.473f,                   0.0f, 3684.9446f,
    },
    {   /* [466] */
        /* x, y, z */  3137.0957f,                   0.0f,  3692.946f,
    },
    {   /* [467] */
        /* x, y, z */  3179.7812f,                   0.0f, 3707.6697f,
    },
    {   /* [468] */
        /* x, y, z */  3155.0332f,                   0.0f,  3728.584f,
    },
    {   /* [469] */
        /* x, y, z */  2876.2551f,                   0.0f, 3916.6208f,
    },
    {   /* [470] */
        /* x, y, z */  2863.5205f,                  -5.0f, 3897.8289f,
    },
    {   /* [471] */
        /* x, y, z */     2869.7f,                  -5.0f,    3906.9f,
    },
    {   /* [472] */
        /* x, y, z */  2856.9504f,                   0.0f,  3888.151f,
    },
    {   /* [473] */
        /* x, y, z */   2937.581f,                   0.0f,  3875.256f,
    },
    {   /* [474] */
        /* x, y, z */   2924.265f,                   0.0f, 3855.5303f,
    },
    {   /* [475] */
        /* x, y, z */  2931.6506f,                   0.0f, 3866.4707f,
    },
    {   /* [476] */
        /* x, y, z */  2918.3362f,                   0.0f,  3846.747f,
    },
    {   /* [477] */
        /* x, y, z */  2790.3162f,                   0.0f, 3970.3652f,
    },
    {   /* [478] */
        /* x, y, z */  3155.3535f,                   0.0f, 3680.6694f,
    },
    {   /* [479] */
        /* x, y, z */  2737.9722f,             6.9789767f, 2986.3618f,
    },
    {   /* [480] */
        /* x, y, z */  2704.9177f,             6.9770136f,   3007.93f,
    },
    {   /* [481] */
        /* x, y, z */  2771.8276f,                   0.0f,   3108.13f,
    },
    {   /* [482] */
        /* x, y, z */  2804.0564f,                   0.0f, 3087.2046f,
    },
    {   /* [483] */
        /* x, y, z */  2771.1284f,             2.7489073f,    3036.5f,
    },
    {   /* [484] */
        /* x, y, z */  2737.2578f,             2.7473302f,  3058.608f,
    },
    {   /* [485] */
        /* x, y, z */  2062.7646f,             40.007492f, 2651.5642f,
    },
    {   /* [486] */
        /* x, y, z */  2067.3728f,             40.001404f, 2662.1008f,
    },
    {   /* [487] */
        /* x, y, z */  2071.5403f,              39.99589f, 2671.6304f,
    },
    {   /* [488] */
        /* x, y, z */  2076.1487f,             39.989807f, 2682.1672f,
    },
    {   /* [489] */
        /* x, y, z */   747.1864f,                   0.0f, 2007.3683f,
    },
    {   /* [490] */
        /* x, y, z */  780.58636f,                   0.0f, 2007.3683f,
    },
    {   /* [491] */
        /* x, y, z */   684.0319f,                   0.0f, 1315.8597f,
    },
    {   /* [492] */
        /* x, y, z */   693.2929f,                   0.0f, 1291.9934f,
    },
    {   /* [493] */
        /* x, y, z */   577.0604f,                   0.0f, 1592.7563f,
    },
    {   /* [494] */
        /* x, y, z */  572.67145f,                   0.0f, 1603.7173f,
    },
    {   /* [495] */
        /* x, y, z */  572.96106f,             40.481438f, 2310.3972f,
    },
    {   /* [496] */
        /* x, y, z */   576.1018f,              40.49924f,  2321.119f,
    },
    {   /* [497] */
        /* x, y, z */  582.53973f,              40.54002f, 2342.9065f,
    },
    {   /* [498] */
        /* x, y, z */   578.9415f,              40.51735f, 2330.8135f,
    },
    {   /* [499] */
        /* x, y, z */  502.73102f,             37.505432f, 2369.3347f,
    },
    {   /* [500] */
        /* x, y, z */  494.41605f,              37.48703f, 2362.5122f,
    },
    {   /* [501] */
        /* x, y, z */   520.6173f,             37.551414f,  2383.999f,
    },
    {   /* [502] */
        /* x, y, z */  510.24664f,             37.525154f, 2375.5015f,
    },
    {   /* [503] */
        /* x, y, z */  471.02753f,             34.491627f, 2451.9575f,
    },
    {   /* [504] */
        /* x, y, z */  460.03427f,             34.484634f, 2451.1382f,
    },
    {   /* [505] */
        /* x, y, z */   494.6389f,              34.50829f,  2453.671f,
    },
    {   /* [506] */
        /* x, y, z */  480.81567f,             34.498913f, 2452.6985f,
    },
    {   /* [507] */
        /* x, y, z */   490.6639f,              31.48566f, 2535.5203f,
    },
    {   /* [508] */
        /* x, y, z */  481.16357f,              31.47329f, 2541.0413f,
    },
    {   /* [509] */
        /* x, y, z */  499.25336f,             31.498625f, 2530.5286f,
    },
    {   /* [510] */
        /* x, y, z */  511.26843f,             31.515465f, 2523.5403f,
    },
    {   /* [511] */
        /* x, y, z */  555.22614f,             28.982656f, 2594.0142f,
    },
    {   /* [512] */
        /* x, y, z */    550.934f,             28.971113f, 2604.0293f,
    },
    {   /* [513] */
        /* x, y, z */   559.1059f,              28.99482f, 2584.9614f,
    },
    {   /* [514] */
        /* x, y, z */   564.4439f,             29.010702f, 2572.6462f,
    },
    {   /* [515] */
        /* x, y, z */   643.9414f,             26.496708f, 2602.0205f,
    },
    {   /* [516] */
        /* x, y, z */   646.2209f,             26.476044f,  2612.791f,
    },
    {   /* [517] */
        /* x, y, z */  638.99194f,              26.54581f, 2578.8486f,
    },
    {   /* [518] */
        /* x, y, z */   641.8811f,              26.51819f, 2592.2856f,
    },
    {   /* [519] */
        /* x, y, z */  723.39307f,             23.457668f, 2558.4387f,
    },
    {   /* [520] */
        /* x, y, z */   731.4029f,              23.42799f,  2565.957f,
    },
    {   /* [521] */
        /* x, y, z */   706.3339f,             23.528402f, 2542.3132f,
    },
    {   /* [522] */
        /* x, y, z */   716.1585f,             23.488575f,  2551.648f,
    },
    {   /* [523] */
        /* x, y, z */   762.0772f,              20.48057f, 2480.6365f,
    },
    {   /* [524] */
        /* x, y, z */   772.7041f,             20.481867f, 2483.6838f,
    },
    {   /* [525] */
        /* x, y, z */  740.50085f,             20.480545f, 2474.4397f,
    },
    {   /* [526] */
        /* x, y, z */   752.4667f,             20.479225f, 2477.8804f,
    },
    {   /* [527] */
        /* x, y, z */  2160.0566f,                   0.0f, 3790.2412f,
    },
    {   /* [528] */
        /* x, y, z */     2155.6f,                   0.0f, 3781.8281f,
    },
    {   /* [529] */
        /* x, y, z */  2205.6826f,                   0.0f,  3860.678f,
    },
    {   /* [530] */
        /* x, y, z */  2200.5938f,                   0.0f, 3850.2024f,
    },
    {   /* [531] */
        /* x, y, z */  2179.5393f,                   0.0f, 3763.8137f,
    },
    {   /* [532] */
        /* x, y, z */  2185.4458f,                   0.0f, 3759.3374f,
    },
    {   /* [533] */
        /* x, y, z */  2179.5393f,                   0.0f, 3763.8137f,
    },
    {   /* [534] */
        /* x, y, z */  2523.0105f,                   0.0f, 3730.3962f,
    },
    {   /* [535] */
        /* x, y, z */   2491.406f,                   0.0f, 3750.7666f,
    },
    {   /* [536] */
        /* x, y, z */   677.6979f,                0.0125f, 1619.7001f,
    },
    {   /* [537] */
        /* x, y, z */   665.9073f,                   0.0f, 1619.7155f,
    },
    {   /* [538] */
        /* x, y, z */  3929.7373f,  5.6982925e-11f, 2706.0347f,
    },
    {   /* [539] */
        /* x, y, z */   3952.569f,  5.8432294e-11f, 2690.8667f,
    },
    {   /* [540] */
        /* x, y, z */  3723.1848f,                   0.0f, 3024.3335f,
    },
    {   /* [541] */
        /* x, y, z */  3737.5437f,                   0.0f, 3015.4211f,
    },
    {   /* [542] */
        /* x, y, z */  2003.8597f,                   0.0f, 3602.4749f,
    },
    {   /* [543] */
        /* x, y, z */  1997.6604f,                   0.0f,  3606.512f,
    },
    {   /* [544] */
        /* x, y, z */  2049.1404f,                   0.0f,  3572.987f,
    },
    {   /* [545] */
        /* x, y, z */  2058.7764f,                   0.0f, 3566.7122f,
    },
    {   /* [546] */
        /* x, y, z */   2422.857f,                   0.0f,  3202.039f,
    },
    {   /* [547] */
        /* x, y, z */  2432.7534f,                   0.0f, 3195.6123f,
    },
    {   /* [548] */
        /* x, y, z */   2544.196f,                   0.0f, 3367.2192f,
    },
    {   /* [549] */
        /* x, y, z */  2534.3228f,                   0.0f, 3373.6814f,
    },
    {   /* [550] */
        /* x, y, z */  2548.8567f,                   0.0f, 3370.3723f,
    },
    {   /* [551] */
        /* x, y, z */  872.71454f,                   0.0f,  357.3445f,
    },
    {   /* [552] */
        /* x, y, z */  4003.2104f,   1.7562175e-10f,  2823.674f,
    },
    {   /* [553] */
        /* x, y, z */  4006.3547f,   1.7562175e-10f, 2828.7527f,
    },
    {   /* [554] */
        /* x, y, z */   4029.606f,   1.8214419e-10f, 2814.2495f,
    },
    {   /* [555] */
        /* x, y, z */  4026.4617f,   1.8214419e-10f,  2809.171f,
    },
    {   /* [556] */
        /* x, y, z */   4034.368f,   1.8770596e-10f, 2821.8752f,
    },
    {   /* [557] */
        /* x, y, z */   4005.637f,                   0.0f,  2848.365f,
    },
    {   /* [558] */
        /* x, y, z */  4045.0242f,   2.0686491e-10f, 2838.9468f,
    },
    {   /* [559] */
        /* x, y, z */   4109.168f,   3.9949777e-10f, 2993.3828f,
    },
    {   /* [560] */
        /* x, y, z */   4132.374f,   3.4691708e-10f, 2978.8667f,
    },
    {   /* [561] */
        /* x, y, z */   4121.324f,   3.7195447e-10f, 2985.7788f,
    },
    {   /* [562] */
        /* x, y, z */   4034.043f,     3.30176e-10f, 2845.6145f,
    },
    {   /* [563] */
        /* x, y, z */  4119.6855f,   3.9116738e-10f,   3010.25f,
    },
    {   /* [564] */
        /* x, y, z */   4142.951f,   3.6387585e-10f, 2995.8093f,
    },
    {   /* [565] */
        /* x, y, z */  4129.5527f,    3.795925e-10f, 3004.1255f,
    },
    {   /* [566] */
        /* x, y, z */   4136.002f,   3.7371412e-10f,    3000.1f,
    },
    {   /* [567] */
        /* x, y, z */  4138.5103f,   3.6908523e-10f,  2998.566f,
    },
    {   /* [568] */
        /* x, y, z */   4138.464f,   3.6913966e-10f, 2998.5947f,
    },
    {   /* [569] */
        /* x, y, z */  4127.4795f,   3.5800768e-10f, 2981.9285f,
    },
    {   /* [570] */
        /* x, y, z */  4127.4585f,    3.580552e-10f, 2981.9417f,
    },
    {   /* [571] */
        /* x, y, z */  4142.5093f,                   0.0f,  3059.839f,
    },
    {   /* [572] */
        /* x, y, z */  3919.8206f,                   0.0f, 3200.3743f,
    },
    {   /* [573] */
        /* x, y, z */  3927.9465f,                   0.0f, 3213.1626f,
    },
    {   /* [574] */
        /* x, y, z */  3924.7847f,                   0.0f, 3208.1865f,
    },
    {   /* [575] */
        /* x, y, z */  3902.8694f,                   0.0f, 3211.0718f,
    },
    {   /* [576] */
        /* x, y, z */   3911.317f,                   0.0f, 3223.9172f,
    },
    {   /* [577] */
        /* x, y, z */   3904.875f,                   0.0f, 3214.0784f,
    },
    {   /* [578] */
        /* x, y, z */  3908.3906f,                   0.0f, 3219.4675f,
    },
    {   /* [579] */
        /* x, y, z */  3855.0056f,                   0.0f,  3245.515f,
    },
    {   /* [580] */
        /* x, y, z */   3643.447f,                   0.0f, 3378.9307f,
    },
    {   /* [581] */
        /* x, y, z */  3651.7642f,                   0.0f, 3391.6045f,
    },
    {   /* [582] */
        /* x, y, z */   3626.452f,                   0.0f, 3389.6484f,
    },
    {   /* [583] */
        /* x, y, z */  3648.5576f,                   0.0f, 3386.7185f,
    },
    {   /* [584] */
        /* x, y, z */  3858.2273f,                   0.0f, 3251.1707f,
    },
    {   /* [585] */
        /* x, y, z */   3631.918f,                   0.0f, 3398.1807f,
    },
    {   /* [586] */
        /* x, y, z */   3628.565f,                   0.0f,  3392.857f,
    },
    {   /* [587] */
        /* x, y, z */   3236.007f,                   0.0f, 3669.7617f,
    },
    {   /* [588] */
        /* x, y, z */   3202.409f,                   0.0f,  3673.546f,
    },
    {   /* [589] */
        /* x, y, z */  3227.2915f,                   0.0f, 3657.0417f,
    },
    {   /* [590] */
        /* x, y, z */  3563.7793f,                   0.0f,  3433.855f,
    },
    {   /* [591] */
        /* x, y, z */   3170.881f,                   0.0f, 3694.4575f,
    },
    {   /* [592] */
        /* x, y, z */  3204.6858f,                   0.0f, 3677.0085f,
    },
    {   /* [593] */
        /* x, y, z */   3208.177f,           0.038323596f, 3682.1833f,
    },
    {   /* [594] */
        /* x, y, z */  3232.7847f,                   0.0f, 3665.0588f,
    },
    {   /* [595] */
        /* x, y, z */  3564.1914f,                   0.0f,  3441.485f,
    },
    {   /* [596] */
        /* x, y, z */   3145.382f,                   0.0f,  3714.403f,
    },
    {   /* [597] */
        /* x, y, z */    2927.42f,                   0.0f, 3860.2039f,
    },
    {   /* [598] */
        /* x, y, z */  2781.8196f,                   0.0f,    3957.6f,
    },
    {   /* [599] */
        /* x, y, z */     2869.7f,                   0.0f,    3906.9f,
    },
    {   /* [600] */
        /* x, y, z */  2679.9285f,                   0.0f,  4025.758f,
    },
    {   /* [601] */
        /* x, y, z */  2688.6804f,                   0.0f, 4038.9216f,
    },
    {   /* [602] */
        /* x, y, z */  2696.4065f,                   0.0f, 4014.7354f,
    },
    {   /* [603] */
        /* x, y, z */  2705.4363f,                   0.0f, 4027.6191f,
    },
    {   /* [604] */
        /* x, y, z */  2683.2246f,                   0.0f, 4030.7158f,
    },
    {   /* [605] */
        /* x, y, z */  2685.0078f,                   0.0f, 4033.3665f,
    },
    {   /* [606] */
        /* x, y, z */  2701.3477f,                   0.0f, 4021.6956f,
    },
    {   /* [607] */
        /* x, y, z */  2787.1821f,                   0.0f, 3965.6567f,
    },
    {   /* [608] */
        /* x, y, z */  2873.0796f,                   0.0f, 3911.9377f,
    },
    {   /* [609] */
        /* x, y, z */   2934.631f,                   0.0f,  3870.886f,
    },
    {   /* [610] */
        /* x, y, z */   3151.977f,                   0.0f, 3724.0935f,
    },
    {   /* [611] */
        /* x, y, z */  3149.5576f,                   0.0f, 3720.5386f,
    },
    {   /* [612] */
        /* x, y, z */  2867.9692f,                   0.0f,  4553.069f,
    },
    {   /* [613] */
        /* x, y, z */  2743.9138f,                   0.0f,  4346.596f,
    },
    {   /* [614] */
        /* x, y, z */   2693.063f,                   0.0f,   4242.05f,
    },
    {   /* [615] */
        /* x, y, z */  2635.8003f,                   0.0f, 4083.3796f,
    },
    {   /* [616] */
        /* x, y, z */   2845.997f,                   0.0f, 4516.4995f,
    },
    {   /* [617] */
        /* x, y, z */  2863.8337f,                   0.0f,  4505.709f,
    },
    {   /* [618] */
        /* x, y, z */  2856.3384f,                   0.0f,  4533.711f,
    },
    {   /* [619] */
        /* x, y, z */   2874.186f,                   0.0f, 4522.9146f,
    },
    {   /* [620] */
        /* x, y, z */  2869.7234f,                   0.0f, 4525.6143f,
    },
    {   /* [621] */
        /* x, y, z */  2869.7537f,                   0.0f,  4525.596f,
    },
    {   /* [622] */
        /* x, y, z */  2858.9653f,                   0.0f, 4508.6543f,
    },
    {   /* [623] */
        /* x, y, z */  2864.9211f,                   0.0f,  4528.519f,
    },
    {   /* [624] */
        /* x, y, z */  2854.5642f,                   0.0f,  4511.317f,
    },
    {   /* [625] */
        /* x, y, z */  2757.7563f,                   0.0f,   4340.36f,
    },
    {   /* [626] */
        /* x, y, z */  2706.8748f,                   0.0f, 4236.0903f,
    },
    {   /* [627] */
        /* x, y, z */  2753.1655f,                   0.0f,  4342.428f,
    },
    {   /* [628] */
        /* x, y, z */  2702.2292f,                   0.0f, 4238.0947f,
    },
    {   /* [629] */
        /* x, y, z */  2668.8137f,                   0.0f,  4133.294f,
    },
    {   /* [630] */
        /* x, y, z */    2663.86f,                   0.0f, 4134.9404f,
    },
    {   /* [631] */
        /* x, y, z */  2675.0544f,                   0.0f,  4131.112f,
    },
    {   /* [632] */
        /* x, y, z */  2655.4688f,                   0.0f, 4137.8794f,
    },
    {   /* [633] */
        /* x, y, z */  2854.7537f,    4.587717e-10f,  4593.158f,
    },
    {   /* [634] */
        /* x, y, z */  2858.3735f,   4.5033824e-10f, 4598.7876f,
    },
    {   /* [635] */
        /* x, y, z */  2612.9229f,                   0.0f,  4754.673f,
    },
    {   /* [636] */
        /* x, y, z */  2603.4448f,                   0.0f,  4761.073f,
    },
    {   /* [637] */
        /* x, y, z */  2588.6567f,                   0.0f,  4767.096f,
    },
    {   /* [638] */
        /* x, y, z */   2572.695f,                   0.0f, 4769.6562f,
    },
    {   /* [639] */
        /* x, y, z */  2555.5967f,                   0.0f,  4769.519f,
    },
    {   /* [640] */
        /* x, y, z */  2538.7612f,                   0.0f, 4767.0723f,
    },
    {   /* [641] */
        /* x, y, z */   2518.875f,                   0.0f,  4760.148f,
    },
    {   /* [642] */
        /* x, y, z */  2501.0369f,                   0.0f,  4749.706f,
    },
    {   /* [643] */
        /* x, y, z */  2486.1282f,                   0.0f, 4736.1514f,
    },
    {   /* [644] */
        /* x, y, z */  2451.2166f,                   0.0f, 4694.0913f,
    },
    {   /* [645] */
        /* x, y, z */  2592.2913f,                   0.0f,  4774.319f,
    },
    {   /* [646] */
        /* x, y, z */  2607.8628f,                   0.0f, 4767.5967f,
    },
    {   /* [647] */
        /* x, y, z */   2574.269f,                   0.0f,  4777.127f,
    },
    {   /* [648] */
        /* x, y, z */  2555.5125f,                   0.0f,  4777.341f,
    },
    {   /* [649] */
        /* x, y, z */  2575.2734f,                   0.0f,  4781.895f,
    },
    {   /* [650] */
        /* x, y, z */   2555.457f,                   0.0f, 4782.4805f,
    },
    {   /* [651] */
        /* x, y, z */   2536.654f,                   0.0f,  4774.606f,
    },
    {   /* [652] */
        /* x, y, z */  2514.6545f,                   0.0f, 4772.0474f,
    },
    {   /* [653] */
        /* x, y, z */  2516.3167f,                   0.0f,  4767.361f,
    },
    {   /* [654] */
        /* x, y, z */  2494.5647f,                   0.0f,  4761.113f,
    },
    {   /* [655] */
        /* x, y, z */  2497.0627f,                   0.0f,   4756.71f,
    },
    {   /* [656] */
        /* x, y, z */  2480.9734f,                   0.0f,  4742.253f,
    },
    {   /* [657] */
        /* x, y, z */   2445.109f,                   0.0f,  4699.135f,
    },
    {   /* [658] */
        /* x, y, z */  2246.6958f,   1.8601758e-10f, 4405.3096f,
    },
    {   /* [659] */
        /* x, y, z */    2254.81f,    2.714743e-10f, 4399.9004f,
    },
    {   /* [660] */
        /* x, y, z */  2241.9543f,   1.3787115e-10f, 4408.4707f,
    },
    {   /* [661] */
        /* x, y, z */  2235.1943f,   1.9647095e-10f,   4389.15f,
    },
    {   /* [662] */
        /* x, y, z */  2243.7078f,   2.8681996e-10f, 4383.2705f,
    },
    {   /* [663] */
        /* x, y, z */  2230.8296f,   1.4559028e-10f,  4391.991f,
    },
    {   /* [664] */
        /* x, y, z */  2239.0273f,   2.3498753e-10f,   4386.44f,
    },
    {   /* [665] */
        /* x, y, z */  2322.9675f,   2.6248706e-10f, 4479.5967f,
    },
    {   /* [666] */
        /* x, y, z */  2312.5515f,    1.916637e-10f, 4486.3896f,
    },
    {   /* [667] */
        /* x, y, z */  2304.8423f,   1.3150361e-10f, 4491.4175f,
    },
    {   /* [668] */
        /* x, y, z */  2300.0564f,   9.755648e-11f, 4494.5386f,
    },
    {   /* [669] */
        /* x, y, z */   2203.008f,                   0.0f, 4325.2007f,
    },
    {   /* [670] */
        /* x, y, z */   2196.697f,                   0.0f, 4330.1294f,
    },
    {   /* [671] */
        /* x, y, z */  1948.8823f,                   0.0f, 3958.7158f,
    },
    {   /* [672] */
        /* x, y, z */  1971.6659f,                   0.0f, 3943.7534f,
    },
    {   /* [673] */
        /* x, y, z */  1957.8263f,                   0.0f, 3972.5903f,
    },
    {   /* [674] */
        /* x, y, z */  1969.0833f,                   0.0f, 3965.1587f,
    },
    {   /* [675] */
        /* x, y, z */   2009.091f,                   0.0f,  4026.248f,
    },
    {   /* [676] */
        /* x, y, z */   1960.197f,                   0.0f, 3951.2852f,
    },
    {   /* [677] */
        /* x, y, z */  1914.2336f,                   0.0f, 3880.5725f,
    },
    {   /* [678] */
        /* x, y, z */  1905.3308f,                   0.0f,  3856.588f,
    },
    {   /* [679] */
        /* x, y, z */  1905.1558f,                   0.0f, 3831.2732f,
    },
    {   /* [680] */
        /* x, y, z */  1913.1857f,                   0.0f, 3807.8013f,
    },
    {   /* [681] */
        /* x, y, z */   2005.756f,   4.6129783e-10f,  3723.039f,
    },
    {   /* [682] */
        /* x, y, z */  2020.7936f,    5.009262e-10f, 3745.9404f,
    },
    {   /* [683] */
        /* x, y, z */   2022.615f,     5.53146e-10f, 3712.0999f,
    },
    {   /* [684] */
        /* x, y, z */  2037.5156f,   6.0039496e-10f, 3735.0894f,
    },
    {   /* [685] */
        /* x, y, z */  2013.2899f,    4.811518e-10f, 3734.5127f,
    },
    {   /* [686] */
        /* x, y, z */  1928.5327f,                   0.0f, 3789.3843f,
    },
    {   /* [687] */
        /* x, y, z */  2031.2655f,    5.805763e-10f, 3725.4463f,
    },
    {   /* [688] */
        /* x, y, z */  1961.2335f,                   0.0f,  3977.872f,
    },
    {   /* [689] */
        /* x, y, z */  1972.3398f,                   0.0f, 3970.1313f,
    },
    {   /* [690] */
        /* x, y, z */  1965.9457f,                   0.0f,  3974.588f,
    },
    {   /* [691] */
        /* x, y, z */  2002.5067f,                   0.0f, 4030.8538f,
    },
    {   /* [692] */
        /* x, y, z */  1953.6238f,                   0.0f,  3955.602f,
    },
    {   /* [693] */
        /* x, y, z */  1897.4379f,                   0.0f, 3857.0515f,
    },
    {   /* [694] */
        /* x, y, z */  1907.2275f,                   0.0f, 3883.4653f,
    },
    {   /* [695] */
        /* x, y, z */  1897.6396f,                   0.0f,  3828.983f,
    },
    {   /* [696] */
        /* x, y, z */  1890.8292f,                   0.0f, 3857.4885f,
    },
    {   /* [697] */
        /* x, y, z */  1891.1813f,                   0.0f,  3827.045f,
    },
    {   /* [698] */
        /* x, y, z */  1897.6265f,                   0.0f, 3828.9788f,
    },
    {   /* [699] */
        /* x, y, z */  1907.0612f,                   0.0f, 3803.4011f,
    },
    {   /* [700] */
        /* x, y, z */  1907.0103f,                   0.0f, 3803.3645f,
    },
    {   /* [701] */
        /* x, y, z */  1924.2355f,                   0.0f, 3782.8057f,
    },
    {   /* [702] */
        /* x, y, z */   1901.534f,                   0.0f, 3799.3828f,
    },
    {   /* [703] */
        /* x, y, z */   2009.113f,   4.7014465e-10f, 3728.1516f,
    },
    {   /* [704] */
        /* x, y, z */  2025.4791f,    5.624401e-10f, 3716.4883f,
    },
    {   /* [705] */
        /* x, y, z */  2027.9766f,   5.7014704e-10f, 3720.3718f,
    },
    {   /* [706] */
        /* x, y, z */  2107.1182f,                   0.0f,  3673.442f,
    },
    {   /* [707] */
        /* x, y, z */   2071.167f,                   0.0f, 3696.8752f,
    },
    {   /* [708] */
        /* x, y, z */  2286.9343f,   3.0221747e-10f, 3540.6055f,
    },
    {   /* [709] */
        /* x, y, z */  2301.4917f,    7.152145e-10f, 3563.8975f,
    },
    {   /* [710] */
        /* x, y, z */  2303.7383f,   2.9949895e-10f, 3529.7178f,
    },
    {   /* [711] */
        /* x, y, z */  2318.6655f,    7.659029e-10f, 3552.7483f,
    },
    {   /* [712] */
        /* x, y, z */  2312.1826f,   5.6334226e-10f,  3542.746f,
    },
    {   /* [713] */
        /* x, y, z */  2294.9897f,    5.307525e-10f, 3553.4944f,
    },
    {   /* [714] */
        /* x, y, z */  2128.3516f,   2.8559008e-10f, 3657.6692f,
    },
    {   /* [715] */
        /* x, y, z */  2290.0833f,   3.9155665e-10f,  3545.644f,
    },
    {   /* [716] */
        /* x, y, z */  2124.8706f,   3.0873115e-10f, 3652.2815f,
    },
    {   /* [717] */
        /* x, y, z */  2290.0103f,   3.8948875e-10f, 3545.5273f,
    },
    {   /* [718] */
        /* x, y, z */   2306.618f,   3.8947887e-10f,  3534.161f,
    },
    {   /* [719] */
        /* x, y, z */  2310.0522f,   4.6954235e-10f, 3539.3884f,
    },
    {   /* [720] */
        /* x, y, z */  2372.4072f,   2.9557182e-10f, 3485.6135f,
    },
    {   /* [721] */
        /* x, y, z */  2535.2317f,   1.2159855e-10f, 3379.1897f,
    },
    {   /* [722] */
        /* x, y, z */  2550.3142f,   2.6309568e-10f, 3402.0862f,
    },
    {   /* [723] */
        /* x, y, z */  2563.2983f,    2.329113e-10f, 3393.5989f,
    },
    {   /* [724] */
        /* x, y, z */  2556.1582f,    1.710451e-10f, 3382.1565f,
    },
    {   /* [725] */
        /* x, y, z */  2655.7395f,                   0.0f, 3315.6138f,
    },
    {   /* [726] */
        /* x, y, z */   2551.829f,   1.3353403e-10f, 3375.2188f,
    },
    {   /* [727] */
        /* x, y, z */  2652.0254f,                   0.0f, 3309.6235f,
    },
    {   /* [728] */
        /* x, y, z */  2736.5337f,                   0.0f, 3242.5547f,
    },
    {   /* [729] */
        /* x, y, z */   2752.172f,                   0.0f, 3265.0847f,
    },
    {   /* [730] */
        /* x, y, z */  2744.2607f,                   0.0f,  3253.687f,
    },
    {   /* [731] */
        /* x, y, z */  2782.6528f,                   0.0f, 3225.0452f,
    },
    {   /* [732] */
        /* x, y, z */  2800.1904f,    1.7958637e-9f, 3210.5354f,
    },
    {   /* [733] */
        /* x, y, z */  2614.5037f,                  19.0f,  2829.579f,
    },
    {   /* [734] */
        /* x, y, z */  2532.3123f,                  26.0f,  2703.784f,
    },
    {   /* [735] */
        /* x, y, z */  2656.7766f,                  15.0f, 2894.7192f,
    },
    {   /* [736] */
        /* x, y, z */   2722.644f,              6.977988f,  2996.433f,
    },
    {   /* [737] */
        /* x, y, z */   2755.662f,             2.7481282f, 3046.6035f,
    },
    {   /* [738] */
        /* x, y, z */  2787.8057f,                   0.0f,  3097.758f,
    },
    {   /* [739] */
        /* x, y, z */  2776.6729f,                   0.0f, 3104.9832f,
    },
    {   /* [740] */
        /* x, y, z */   2742.102f,              2.747574f, 3055.4434f,
    },
    {   /* [741] */
        /* x, y, z */   2709.726f,              6.977324f, 3004.7705f,
    },
    {   /* [742] */
        /* x, y, z */  2647.6306f,                  15.0f,  2900.776f,
    },
    {   /* [743] */
        /* x, y, z */  2605.1973f,                  19.0f,  2835.487f,
    },
    {   /* [744] */
        /* x, y, z */  2523.4272f,                  26.0f, 2709.4312f,
    },
    {   /* [745] */
        /* x, y, z */  2502.9019f,                  27.0f, 2677.6035f,
    },
    {   /* [746] */
        /* x, y, z */  2473.3032f,                  28.0f, 2651.3594f,
    },
    {   /* [747] */
        /* x, y, z */   2441.477f,                  29.0f, 2631.7065f,
    },
    {   /* [748] */
        /* x, y, z */  2407.2659f,                  30.0f, 2614.4155f,
    },
    {   /* [749] */
        /* x, y, z */  2372.1846f,                  31.0f, 2603.7505f,
    },
    {   /* [750] */
        /* x, y, z */  2336.2625f,                  32.0f, 2599.5308f,
    },
    {   /* [751] */
        /* x, y, z */  2300.1028f,                  34.0f, 2601.4321f,
    },
    {   /* [752] */
        /* x, y, z */  2264.3381f,                  35.0f, 2606.5227f,
    },
    {   /* [753] */
        /* x, y, z */  2228.7527f,                  36.0f,  2614.782f,
    },
    {   /* [754] */
        /* x, y, z */  2194.2158f,                  37.0f, 2625.8547f,
    },
    {   /* [755] */
        /* x, y, z */  2073.7952f,             39.992912f,  2676.786f,
    },
    {   /* [756] */
        /* x, y, z */  1952.8925f,                  43.0f, 2728.1733f,
    },
    {   /* [757] */
        /* x, y, z */  1918.8259f,                  44.0f,  2742.252f,
    },
    {   /* [758] */
        /* x, y, z */   1878.763f,                  45.0f, 2751.2026f,
    },
    {   /* [759] */
        /* x, y, z */  1838.9419f,                  46.0f, 2754.9304f,
    },
    {   /* [760] */
        /* x, y, z */  1799.5331f,                  47.0f,  2753.632f,
    },
    {   /* [761] */
        /* x, y, z */  1760.3553f,                  48.0f, 2750.1787f,
    },
    {   /* [762] */
        /* x, y, z */  1723.1918f,                  49.0f, 2743.1543f,
    },
    {   /* [763] */
        /* x, y, z */  1681.8062f,                  50.0f, 2730.3662f,
    },
    {   /* [764] */
        /* x, y, z */  1541.8386f,                  51.0f,  2673.464f,
    },
    {   /* [765] */
        /* x, y, z */  1401.8616f,                  53.0f, 2616.6228f,
    },
    {   /* [766] */
        /* x, y, z */  1261.8842f,                  55.0f, 2559.7812f,
    },
    {   /* [767] */
        /* x, y, z */  1121.8966f,                  53.0f, 2502.9358f,
    },
    {   /* [768] */
        /* x, y, z */  981.91583f,                  51.0f,  2446.093f,
    },
    {   /* [769] */
        /* x, y, z */   842.1311f,                  50.0f, 2388.9585f,
    },
    {   /* [770] */
        /* x, y, z */  772.41156f,                  47.0f, 2362.5132f,
    },
    {   /* [771] */
        /* x, y, z */   696.9971f,                  44.0f, 2343.9138f,
    },
    {   /* [772] */
        /* x, y, z */   619.8117f,                  42.0f, 2330.3726f,
    },
    {   /* [773] */
        /* x, y, z */   580.4695f,             40.528385f, 2336.0293f,
    },
    {   /* [774] */
        /* x, y, z */   543.3662f,             39.005558f, 2352.7815f,
    },
    {   /* [775] */
        /* x, y, z */  514.28906f,             37.537937f, 2378.8184f,
    },
    {   /* [776] */
        /* x, y, z */    493.916f,             36.061977f, 2414.3943f,
    },
    {   /* [777] */
        /* x, y, z */  486.51938f,             34.503647f, 2453.1123f,
    },
    {   /* [778] */
        /* x, y, z */  488.48538f,                  33.0f, 2492.8923f,
    },
    {   /* [779] */
        /* x, y, z */   503.9264f,             31.506914f, 2527.8127f,
    },
    {   /* [780] */
        /* x, y, z */  528.28613f,                  30.0f, 2558.6074f,
    },
    {   /* [781] */
        /* x, y, z */   561.2921f,             29.002918f, 2579.8604f,
    },
    {   /* [782] */
        /* x, y, z */   602.2557f,             28.020185f, 2589.9712f,
    },
    {   /* [783] */
        /* x, y, z */  640.74585f,             26.531961f, 2586.9216f,
    },
    {   /* [784] */
        /* x, y, z */  679.99744f,                  25.0f, 2572.9197f,
    },
    {   /* [785] */
        /* x, y, z */  712.17786f,             23.508041f, 2547.8303f,
    },
    {   /* [786] */
        /* x, y, z */    733.449f,                  22.0f,  2515.124f,
    },
    {   /* [787] */
        /* x, y, z */   747.2362f,             20.479872f, 2476.3806f,
    },
    {   /* [788] */
        /* x, y, z */  752.89417f,                  19.0f, 2437.2866f,
    },
    {   /* [789] */
        /* x, y, z */   752.8614f,                  16.0f, 2360.2153f,
    },
    {   /* [790] */
        /* x, y, z */   752.8614f,             10.003457f, 2143.8853f,
    },
    {   /* [791] */
        /* x, y, z */   753.1296f,                   0.0f, 1927.3478f,
    },
    {   /* [792] */
        /* x, y, z */   753.1296f,             10.003412f,  2143.884f,
    },
    {   /* [793] */
        /* x, y, z */   743.0788f,   8.403263e-11f, 1883.6982f,
    },
    {   /* [794] */
        /* x, y, z */   743.0788f,   1.5506159e-10f,  1863.679f,
    },
    {   /* [795] */
        /* x, y, z */  753.88544f,  7.0504096e-11f, 1883.6982f,
    },
    {   /* [796] */
        /* x, y, z */  753.88544f,                   0.0f, 1907.3826f,
    },
    {   /* [797] */
        /* x, y, z */  748.78253f,                   0.0f, 1907.3826f,
    },
    {   /* [798] */
        /* x, y, z */   748.2736f,    1.430614e-10f,  1863.679f,
    },
    {   /* [799] */
        /* x, y, z */  748.70264f,   7.699231e-11f, 1883.6982f,
    },
    {   /* [800] */
        /* x, y, z */  764.89746f,   1.0465989e-10f,  1863.679f,
    },
    {   /* [801] */
        /* x, y, z */  764.64984f,   5.702846e-11f, 1883.6982f,
    },
    {   /* [802] */
        /* x, y, z */   764.3568f,                   0.0f, 1907.3826f,
    },
    {   /* [803] */
        /* x, y, z */   764.1098f,                   0.0f, 1927.3478f,
    },
    {   /* [804] */
        /* x, y, z */  765.14514f,    1.490685e-10f, 1843.6597f,
    },
    {   /* [805] */
        /* x, y, z */   743.0788f,   2.2609056e-10f, 1843.6597f,
    },
    {   /* [806] */
        /* x, y, z */   748.1937f,   2.0823702e-10f, 1843.6597f,
    },
    {   /* [807] */
        /* x, y, z */   751.5898f,   1.9179552e-10f, 1843.7911f,
    },
    {   /* [808] */
        /* x, y, z */  752.81274f,   1.3257588e-10f,  1863.679f,
    },
    {   /* [809] */
        /* x, y, z */  757.61456f,   1.2148357e-10f,  1863.679f,
    },
    {   /* [810] */
        /* x, y, z */  757.61456f,    1.753538e-10f, 1843.6597f,
    },
    {   /* [811] */
        /* x, y, z */   748.1113f,                   0.0f, 1807.5237f,
    },
    {   /* [812] */
        /* x, y, z */   779.5179f,                   0.0f,    1807.5f,
    },
    {   /* [813] */
        /* x, y, z */   762.0354f,                   0.0f, 1807.5132f,
    },
    {   /* [814] */
        /* x, y, z */  762.50354f,                   0.0f, 1674.7744f,
    },
    {   /* [815] */
        /* x, y, z */   750.7586f,                   0.0f, 1646.4677f,
    },
    {   /* [816] */
        /* x, y, z */   767.2237f,                   0.0f,  1647.905f,
    },
    {   /* [817] */
        /* x, y, z */   763.9379f,                   0.0f, 1667.9187f,
    },
    {   /* [818] */
        /* x, y, z */  760.64105f,                   0.0f, 1647.3303f,
    },
    {   /* [819] */
        /* x, y, z */   755.9994f,                   0.0f, 1646.9252f,
    },
    {   /* [820] */
        /* x, y, z */   755.9674f,                   0.0f, 1646.9224f,
    },
    {   /* [821] */
        /* x, y, z */   754.7134f,                   0.0f, 1667.1116f,
    },
    {   /* [822] */
        /* x, y, z */   754.2082f,                   0.0f,  1674.019f,
    },
    {   /* [823] */
        /* x, y, z */  753.83685f,                   0.0f, 1807.5194f,
    },
    {   /* [824] */
        /* x, y, z */   739.6519f,                   0.0f, 1607.5143f,
    },
    {   /* [825] */
        /* x, y, z */  700.07263f,                   0.0f, 1607.6183f,
    },
    {   /* [826] */
        /* x, y, z */  680.08044f,                   0.0f, 1607.6183f,
    },
    {   /* [827] */
        /* x, y, z */  680.08044f,                   0.0f,  1613.931f,
    },
    {   /* [828] */
        /* x, y, z */  600.36975f,                   0.0f, 1593.7394f,
    },
    {   /* [829] */
        /* x, y, z */  645.27765f,                   0.0f, 1593.7394f,
    },
    {   /* [830] */
        /* x, y, z */   621.2323f,                   0.0f, 1593.7394f,
    },
    {   /* [831] */
        /* x, y, z */   707.8405f,                   0.0f, 1385.9688f,
    },
    {   /* [832] */
        /* x, y, z */   687.6162f,                   0.0f, 1377.9237f,
    },
    {   /* [833] */
        /* x, y, z */  715.56274f,                   0.0f, 1367.4434f,
    },
    {   /* [834] */
        /* x, y, z */   695.1534f,                   0.0f, 1359.2797f,
    },
    {   /* [835] */
        /* x, y, z */   693.1282f,                   0.0f, 1380.1163f,
    },
    {   /* [836] */
        /* x, y, z */   697.8272f,                   0.0f, 1381.9856f,
    },
    {   /* [837] */
        /* x, y, z */  700.07117f,                   0.0f, 1361.2468f,
    },
    {   /* [838] */
        /* x, y, z */   693.0124f,                   0.0f, 1380.0703f,
    },
    {   /* [839] */
        /* x, y, z */   705.6304f,                   0.0f, 1363.4705f,
    },
    {   /* [840] */
        /* x, y, z */  756.13513f,                   0.0f, 1329.2361f,
    },
    {   /* [841] */
        /* x, y, z */  819.52594f,                   0.0f,  1353.888f,
    },
    {   /* [842] */
        /* x, y, z */   985.7578f,                   0.0f,  822.8854f,
    },
    {   /* [843] */
        /* x, y, z */  978.35406f,                   0.0f,  820.3967f,
    },
    {   /* [844] */
        /* x, y, z */   990.2048f,                   0.4f,  810.7079f,
    },
    {   /* [845] */
        /* x, y, z */   995.2654f,                   1.0f,  798.2744f,
    },
    {   /* [846] */
        /* x, y, z */  1001.1665f,                  1.25f, 785.99615f,
    },
    {   /* [847] */
        /* x, y, z */  1007.5155f,                   1.0f, 774.44995f,
    },
    {   /* [848] */
        /* x, y, z */  1014.1981f,                   0.4f, 763.36285f,
    },
    {   /* [849] */
        /* x, y, z */  1021.7451f,                   0.0f,  752.7993f,
    },
    {   /* [850] */
        /* x, y, z */   1053.553f,                   0.0f,  706.1746f,
    },
    {   /* [851] */
        /* x, y, z */   982.7019f,                   0.4f, 808.12354f,
    },
    {   /* [852] */
        /* x, y, z */  987.91583f,                   1.0f,  795.4827f,
    },
    {   /* [853] */
        /* x, y, z */   993.6544f,                  1.25f,  783.2454f,
    },
    {   /* [854] */
        /* x, y, z */ 1000.09674f,                   1.0f,  771.6487f,
    },
    {   /* [855] */
        /* x, y, z */ 1007.25183f,                   0.4f,  760.2005f,
    },
    {   /* [856] */
        /* x, y, z */ 1015.02484f,                   0.0f,  748.9377f,
    },
    {   /* [857] */
        /* x, y, z */  1097.6716f,                   0.0f,  616.8091f,
    },
    {   /* [858] */
        /* x, y, z */  1119.5195f,                   0.0f,  632.2745f,
    },
    {   /* [859] */
        /* x, y, z */  1108.5413f,                   0.0f, 624.50336f,
    },
    {   /* [860] */
        /* x, y, z */   1057.367f,                   0.0f, 686.54974f,
    },
    {   /* [861] */
        /* x, y, z */   1130.997f,                   0.0f, 615.37933f,
    },
    {   /* [862] */
        /* x, y, z */  1105.7343f,                   0.0f, 597.37964f,
    },
    {   /* [863] */
        /* x, y, z */  1119.9639f,                   0.0f, 607.51825f,
    },
    {   /* [864] */
        /* x, y, z */  1165.5244f,                   0.0f,  540.3571f,
    },
    {   /* [865] */
        /* x, y, z */  1113.8655f,                   0.0f, 603.17316f,
    },
    {   /* [866] */
        /* x, y, z */  1165.5476f,                   0.0f,  540.3671f,
    },
    {   /* [867] */
        /* x, y, z */  1159.8901f,                   0.0f, 537.93274f,
    },
    {   /* [868] */
        /* x, y, z */  1142.8497f,                   0.0f,  470.6202f,
    },
    {   /* [869] */
        /* x, y, z */  1129.7932f,                   0.0f,  488.3338f,
    },
    {   /* [870] */
        /* x, y, z */  1129.6228f,                   0.0f,  461.0106f,
    },
    {   /* [871] */
        /* x, y, z */  1116.5802f,                   0.0f, 478.83542f,
    },
    {   /* [872] */
        /* x, y, z */  1053.1415f,                   0.0f, 405.44537f,
    },
    {   /* [873] */
        /* x, y, z */  1040.3665f,                   0.0f, 423.39935f,
    },
    {   /* [874] */
        /* x, y, z */  1046.8065f,                   0.0f, 414.34854f,
    },
    {   /* [875] */
        /* x, y, z */  1123.2261f,                   0.0f, 469.75275f,
    },
    {   /* [876] */
        /* x, y, z */   1043.743f,                   0.0f,   418.654f,
    },
    {   /* [877] */
        /* x, y, z */  1120.0692f,                   0.0f,  474.0671f,
    },
    {   /* [878] */
        /* x, y, z */  948.40094f,                   0.0f,  360.9344f,
    },
    {   /* [879] */
        /* x, y, z */   914.6516f,                   0.0f,  353.0469f,
    },
    {   /* [880] */
        /* x, y, z */  895.17633f,                   0.0f, 348.49536f,
    },
    {   /* [881] */
        /* x, y, z */   831.7811f,                   0.0f,  333.6794f,
    },
    {   /* [882] */
        /* x, y, z */   831.7699f,                   0.0f, 333.77576f,
    },
    {   /* [883] */
        /* x, y, z */  831.15894f,                   0.0f,  339.0113f,
    },
    {   /* [884] */
        /* x, y, z */   831.1429f,                   0.0f, 339.14908f,
    },
    {   /* [885] */
        /* x, y, z */   893.9537f,                   0.0f, 353.79126f,
    },
    {   /* [886] */
        /* x, y, z */   948.5233f,                   0.0f,  366.5123f,
    },
    {   /* [887] */
        /* x, y, z */  913.43146f,                   0.0f, 358.33185f,
    },
    {   /* [888] */
        /* x, y, z */  4170.3813f,   4.8075044e-10f, 3056.4597f,
    },
    {   /* [889] */
        /* x, y, z */   4177.228f,    4.729244e-10f, 3052.0579f,
    },
    {   /* [890] */
        /* x, y, z */  4184.2134f,   4.7572213e-10f,   3063.73f,
    },
    {   /* [891] */
        /* x, y, z */  4161.2075f,   5.1004007e-10f, 3078.6436f,
    },
    {   /* [892] */
        /* x, y, z */  3852.3574f,                   0.0f, 3240.8662f,
    },
    {   /* [893] */
        /* x, y, z */  3563.7793f,                   0.0f,  3433.855f,
    },
    {   /* [894] */
        /* x, y, z */  3563.4592f,                   0.0f, 3427.9316f,
    },
    {   /* [895] */
        /* x, y, z */  3172.8306f,                   0.0f, 3697.3743f,
    },
    {   /* [896] */
        /* x, y, z */   3141.162f,                   0.0f, 3708.2021f,
    },
    {   /* [897] */
        /* x, y, z */  2629.7983f,                   0.0f, 4066.1433f,
    },
    {   /* [898] */
        /* x, y, z */  2600.9224f,                   0.0f, 4067.2622f,
    },
    {   /* [899] */
        /* x, y, z */  2616.1396f,                   0.0f,  4060.431f,
    },
    {   /* [900] */
        /* x, y, z */  2619.8845f,                   0.0f,  4071.296f,
    },
    {   /* [901] */
        /* x, y, z */  2626.0208f,                   0.0f,  4089.098f,
    },
    {   /* [902] */
        /* x, y, z */  2898.1077f,                   0.0f, 4591.9146f,
    },
    {   /* [903] */
        /* x, y, z */  2875.7751f,                   0.0f, 4547.9155f,
    },
    {   /* [904] */
        /* x, y, z */  2892.9656f,                   0.0f, 4581.7837f,
    },
    {   /* [905] */
        /* x, y, z */  2910.4404f,                   0.0f, 4591.2607f,
    },
    {   /* [906] */
        /* x, y, z */  2879.1074f,                   0.0f,  4612.243f,
    },
    {   /* [907] */
        /* x, y, z */  2608.4114f,                   0.0f,  4748.033f,
    },
    {   /* [908] */
        /* x, y, z */   2633.342f,                   0.0f, 4773.8438f,
    },
    {   /* [909] */
        /* x, y, z */  2647.3813f,                   0.0f, 4764.4355f,
    },
    {   /* [910] */
        /* x, y, z */  2617.4355f,                   0.0f, 4761.3145f,
    },
    {   /* [911] */
        /* x, y, z */  2525.0425f,                   0.0f,  4792.635f,
    },
    {   /* [912] */
        /* x, y, z */  2514.2358f,                   0.0f,  4788.509f,
    },
    {   /* [913] */
        /* x, y, z */   2318.119f,   2.2951815e-10f,  4482.759f,
    },
    {   /* [914] */
        /* x, y, z */  2604.2185f,                   0.0f, 4527.7627f,
    },
    {   /* [915] */
        /* x, y, z */    2610.72f,                   0.0f, 4537.6353f,
    },
    {   /* [916] */
        /* x, y, z */  2469.5767f,                   0.0f, 4632.6475f,
    },
    {   /* [917] */
        /* x, y, z */   2296.035f,                   0.0f,  4508.662f,
    },
    {   /* [918] */
        /* x, y, z */  2302.6895f,                   0.0f, 4518.4062f,
    },
    {   /* [919] */
        /* x, y, z */   2341.006f,    2.3201845e-9f,  4497.253f,
    },
    {   /* [920] */
        /* x, y, z */  2369.4858f,                   0.0f, 4478.4077f,
    },
    {   /* [921] */
        /* x, y, z */  2430.2666f,   1.8147832e-10f,  4638.429f,
    },
    {   /* [922] */
        /* x, y, z */   2434.614f,    1.9340116e-9f, 4635.6035f,
    },
    {   /* [923] */
        /* x, y, z */  2462.0452f,                   0.0f, 4617.8047f,
    },
    {   /* [924] */
        /* x, y, z */  2312.2522f,   8.909426e-11f, 4512.6045f,
    },
    {   /* [925] */
        /* x, y, z */  2331.3696f,   2.0785679e-10f,  4502.398f,
    },
    {   /* [926] */
        /* x, y, z */  2325.3755f,   1.7393831e-10f,  4505.598f,
    },
    {   /* [927] */
        /* x, y, z */   2320.248f,   8.354627e-11f, 4524.4487f,
    },
    {   /* [928] */
        /* x, y, z */  2325.0256f,  1.13594086e-10f, 4521.2095f,
    },
    {   /* [929] */
        /* x, y, z */   2332.441f,   1.6417222e-10f, 4516.1816f,
    },
    {   /* [930] */
        /* x, y, z */  2342.8792f,   2.2919033e-10f,  4509.104f,
    },
    {   /* [931] */
        /* x, y, z */   2316.912f,    8.58608e-11f, 4519.5073f,
    },
    {   /* [932] */
        /* x, y, z */  2321.7883f,   1.1815003e-10f,   4516.27f,
    },
    {   /* [933] */
        /* x, y, z */  2329.2104f,   1.6863758e-10f, 4511.3423f,
    },
    {   /* [934] */
        /* x, y, z */  2339.6902f,   2.3093148e-10f, 4504.3843f,
    },
    {   /* [935] */
        /* x, y, z */  2334.8967f,    2.024374e-10f,  4507.567f,
    },
    {   /* [936] */
        /* x, y, z */   2629.786f,  1.841266e-12f, 4726.6777f,
    },
    {   /* [937] */
        /* x, y, z */  2638.0518f, 1.7576355e-12f,  4738.557f,
    },
    {   /* [938] */
        /* x, y, z */  2645.4395f, 1.6892446e-12f, 4749.1743f,
    },
    {   /* [939] */
        /* x, y, z */   2633.059f, 1.8081504e-12f,  4731.382f,
    },
    {   /* [940] */
        /* x, y, z */   2639.642f, 1.2949067e-12f,  4753.097f,
    },
    {   /* [941] */
        /* x, y, z */  2632.1965f, 1.3480884e-12f, 4742.3125f,
    },
    {   /* [942] */
        /* x, y, z */   2627.325f, 1.3874891e-12f,  4735.256f,
    },
    {   /* [943] */
        /* x, y, z */   2634.685f,  1.2597301e-11f,  4723.373f,
    },
    {   /* [944] */
        /* x, y, z */  2643.0078f,  1.2209497e-11f, 4735.2314f,
    },
    {   /* [945] */
        /* x, y, z */  2650.4304f,  1.1894349e-11f, 4745.8076f,
    },
    {   /* [946] */
        /* x, y, z */   2642.033f, 1.7207804e-12f,  4744.279f,
    },
    {   /* [947] */
        /* x, y, z */  2647.0088f,  1.2039212e-11f, 4740.9326f,
    },
    {   /* [948] */
        /* x, y, z */  2880.9893f,                   0.0f,  4558.188f,
    },
    {   /* [949] */
        /* x, y, z */   2862.295f,   1.9698115e-10f, 4570.2817f,
    },
    {   /* [950] */
        /* x, y, z */  2890.4976f,                   0.0f, 4552.0366f,
    },
    {   /* [951] */
        /* x, y, z */   2880.855f,                   0.0f,  4544.562f,
    },
    {   /* [952] */
        /* x, y, z */   2877.829f,                   0.0f,  4539.351f,
    },
    {   /* [953] */
        /* x, y, z */  2882.3171f,                   0.0f,  4536.428f,
    },
    {   /* [954] */
        /* x, y, z */   2873.018f,                   0.0f,  4542.484f,
    },
    {   /* [955] */
        /* x, y, z */  2864.8176f,                   0.0f, 4547.8237f,
    },
    {   /* [956] */
        /* x, y, z */  2649.6575f,                   0.0f,  4032.168f,
    },
    {   /* [957] */
        /* x, y, z */  2653.8755f,                   0.0f, 4043.1855f,
    },
    {   /* [958] */
        /* x, y, z */  2659.7217f,                   0.0f,  4058.455f,
    },
    {   /* [959] */
        /* x, y, z */  2656.7966f,                   0.0f,  4050.724f,
    },
    {   /* [960] */
        /* x, y, z */   2654.581f,                   0.0f, 4028.7473f,
    },
    {   /* [961] */
        /* x, y, z */  2658.8933f,                   0.0f, 4039.8289f,
    },
    {   /* [962] */
        /* x, y, z */   2664.807f,                   0.0f, 4055.0251f,
    },
    {   /* [963] */
        /* x, y, z */  2662.0334f,                   0.0f, 4047.8286f,
    },
    {   /* [964] */
        /* x, y, z */  2661.0422f,                   0.0f,  4045.351f,
    },
    {   /* [965] */
        /* x, y, z */  2655.8584f,                   0.0f, 4048.3647f,
    },
    {   /* [966] */
        /* x, y, z */     2643.8f,                   0.0f,   4047.79f,
    },
    {   /* [967] */
        /* x, y, z */  2647.5244f,                   0.0f, 4056.9302f,
    },
    {   /* [968] */
        /* x, y, z */  3165.9893f,                   0.0f,   3696.72f,
    },
    {   /* [969] */
        /* x, y, z */  3168.1355f,                   0.0f, 3700.0957f,
    },
    {   /* [970] */
        /* x, y, z */  3155.2595f,                   0.0f, 3680.7327f,
    },
    {   /* [971] */
        /* x, y, z */  3175.6697f,                   0.0f, 3711.1443f,
    },
    {   /* [972] */
        /* x, y, z */  3176.7012f,                   0.0f, 3703.0974f,
    },
    {   /* [973] */
        /* x, y, z */  3600.7966f,                   0.0f, 3405.8276f,
    },
    {   /* [974] */
        /* x, y, z */  3601.8481f,                   0.0f, 3423.9136f,
    },
    {   /* [975] */
        /* x, y, z */   3601.078f,                   0.0f, 3410.2603f,
    },
    {   /* [976] */
        /* x, y, z */   3600.012f,                   0.0f, 3392.3323f,
    },
    {   /* [977] */
        /* x, y, z */  3606.6406f,                   0.0f, 3402.1423f,
    },
    {   /* [978] */
        /* x, y, z */   3607.558f,                   0.0f, 3420.2178f,
    },
    {   /* [979] */
        /* x, y, z */  3606.8909f,                   0.0f,  3406.843f,
    },
    {   /* [980] */
        /* x, y, z */  3605.9314f,                   0.0f, 3388.1704f,
    },
    {   /* [981] */
        /* x, y, z */  3601.4846f,                   0.0f, 3417.6611f,
    },
    {   /* [982] */
        /* x, y, z */  3607.2427f,                   0.0f, 3414.0068f,
    },
    {   /* [983] */
        /* x, y, z */   3594.867f,                   0.0f, 3414.1235f,
    },
    {   /* [984] */
        /* x, y, z */   3596.163f,                   0.0f,   3427.61f,
    },
    {   /* [985] */
        /* x, y, z */  3594.3403f,                   0.0f,   3409.65f,
    },
    {   /* [986] */
        /* x, y, z */  4003.4912f,  9.4253425e-11f, 2833.8018f,
    },
    {   /* [987] */
        /* x, y, z */  4015.6018f,    2.488078e-10f,  2853.179f,
    },
    {   /* [988] */
        /* x, y, z */  4008.4177f,    1.560735e-10f, 2841.6846f,
    },
    {   /* [989] */
        /* x, y, z */   4002.961f,                   0.0f, 2844.0962f,
    },
    {   /* [990] */
        /* x, y, z */  4011.0762f,   1.9506034e-10f, 2845.9377f,
    },
    {   /* [991] */
        /* x, y, z */  4017.1282f,    3.814361e-10f, 2845.8525f,
    },
    {   /* [992] */
        /* x, y, z */  4011.2673f,    2.694707e-10f,   2836.55f,
    },
    {   /* [993] */
        /* x, y, z */  4152.3066f,   3.8546388e-10f, 3026.1936f,
    },
    {   /* [994] */
        /* x, y, z */   4154.903f,   3.8758294e-10f,  3024.484f,
    },
    {   /* [995] */
        /* x, y, z */   4159.134f,    3.898224e-10f, 3021.7314f,
    },
    {   /* [996] */
        /* x, y, z */   4145.836f,    3.828829e-10f, 3030.3828f,
    },
    {   /* [997] */
        /* x, y, z */  4136.1636f,   3.7811623e-10f, 3036.6758f,
    },
    {   /* [998] */
        /* x, y, z */  4149.1934f,   3.8323855e-10f, 3021.1855f,
    },
    {   /* [999] */
        /* x, y, z */   4151.689f,    3.840464e-10f, 3019.5764f,
    },
    {   /* [1000] */
        /* x, y, z */   4156.044f,   3.8486836e-10f,  3016.782f,
    },
    {   /* [1001] */
        /* x, y, z */  4142.7085f,   3.8225087e-10f,  3025.339f,
    },
    {   /* [1002] */
        /* x, y, z */  4163.1777f,   4.0839537e-10f, 3028.5093f,
    },
    {   /* [1003] */
        /* x, y, z */  4156.2524f,   4.0664727e-10f, 3032.8494f,
    },
    {   /* [1004] */
        /* x, y, z */  4144.7065f,   2.5288402e-10f,  3040.384f,
    },
    {   /* [1005] */
        /* x, y, z */    3871.61f,                   0.0f, 3263.7927f,
    },
    {   /* [1006] */
        /* x, y, z */  3885.8833f,                   0.0f, 3254.7444f,
    },
    {   /* [1007] */
        /* x, y, z */  3888.1746f,                   0.0f, 3232.5857f,
    },
    {   /* [1008] */
        /* x, y, z */  3884.5422f,                   0.0f, 3226.9016f,
    },
    {   /* [1009] */
        /* x, y, z */  3891.0212f,                   0.0f, 3237.0427f,
    },
    {   /* [1010] */
        /* x, y, z */  3876.2708f,                   0.0f, 3213.9485f,
    },
    {   /* [1011] */
        /* x, y, z */  3882.6025f,                   0.0f, 3223.8618f,
    },
    {   /* [1012] */
        /* x, y, z */  3883.1628f,                   0.0f,  3235.817f,
    },
    {   /* [1013] */
        /* x, y, z */  3879.3132f,                   0.0f, 3229.8127f,
    },
    {   /* [1014] */
        /* x, y, z */  3886.0232f,                   0.0f,  3240.275f,
    },
    {   /* [1015] */
        /* x, y, z */  3877.5417f,                   0.0f, 3227.0557f,
    },
    {   /* [1016] */
        /* x, y, z */  3871.1982f,                   0.0f,  3217.169f,
    },
    {   /* [1017] */
        /* x, y, z */  3879.5806f,                   0.0f, 3244.3894f,
    },
    {   /* [1018] */
        /* x, y, z */  3872.9956f,                   0.0f, 3233.3298f,
    },
    {   /* [1019] */
        /* x, y, z */  3871.4277f,                   0.0f, 3230.5212f,
    },
    {   /* [1020] */
        /* x, y, z */  2666.7751f,    5.30278e-11f, 4727.6396f,
    },
    {   /* [1021] */
        /* x, y, z */  2670.1758f,  5.2268547e-11f,  4732.489f,
    },
    {   /* [1022] */
        /* x, y, z */  2662.7905f,  5.3930287e-11f,  4721.958f,
    },
    {   /* [1023] */
        /* x, y, z */  2346.0103f,   1.4541673e-10f, 4536.5063f,
    },
    {   /* [1024] */
        /* x, y, z */  2338.6416f,   1.0071382e-10f, 4541.3843f,
    },
    {   /* [1025] */
        /* x, y, z */  2333.8306f,   7.412185e-11f,  4544.569f,
    },
    {   /* [1026] */
        /* x, y, z */  2241.5974f,   4.1634876e-10f, 4358.9814f,
    },
    {   /* [1027] */
        /* x, y, z */  2230.2314f,   3.0544692e-10f,  4363.085f,
    },
    {   /* [1028] */
        /* x, y, z */  2215.0222f,   1.5655832e-10f,  4368.575f,
    },
    {   /* [1029] */
        /* x, y, z */  2226.7686f,    3.102334e-10f,  4357.898f,
    },
    {   /* [1030] */
        /* x, y, z */   2238.122f,   4.2292003e-10f,   4353.83f,
    },
    {   /* [1031] */
        /* x, y, z */  2211.5056f,    1.589984e-10f,  4363.366f,
    },
    {   /* [1032] */
        /* x, y, z */  2221.1853f,   2.5491195e-10f, 4359.8984f,
    },
    {   /* [1033] */
        /* x, y, z */  2224.6797f,    2.510989e-10f,  4365.089f,
    },
    {   /* [1034] */
        /* x, y, z */  2214.8176f,   2.1279692e-10f, 4362.1987f,
    },
    {   /* [1035] */
        /* x, y, z */  2218.3623f,    2.099842e-10f,  4367.383f,
    },
    {   /* [1036] */
        /* x, y, z */  2209.2236f,                   0.0f, 4320.3467f,
    },
    {   /* [1037] */
        /* x, y, z */   2029.925f,                   0.0f,  4033.304f,
    },
    {   /* [1038] */
        /* x, y, z */  2018.3584f,                   0.0f,  4041.037f,
    },
    {   /* [1039] */
        /* x, y, z */  2007.1444f,                   0.0f, 4048.5342f,
    },
    {   /* [1040] */
        /* x, y, z */   2033.193f,                   0.0f, 4038.3403f,
    },
    {   /* [1041] */
        /* x, y, z */  2021.6638f,                   0.0f, 4046.1238f,
    },
    {   /* [1042] */
        /* x, y, z */  2010.4799f,                   0.0f, 4053.6746f,
    },
    {   /* [1043] */
        /* x, y, z */   2015.268f,                   0.0f,  4050.442f,
    },
    {   /* [1044] */
        /* x, y, z */  2011.9338f,                   0.0f, 4045.3323f,
    },
    {   /* [1045] */
        /* x, y, z */  2015.4894f,                   0.0f, 4021.7725f,
    },
    {   /* [1046] */
        /* x, y, z */   2025.278f,                   0.0f,  4036.411f,
    },
    {   /* [1047] */
        /* x, y, z */  2004.6113f,                   0.0f, 4044.7424f,
    },
    {   /* [1048] */
        /* x, y, z */  2015.8466f,                   0.0f, 4037.0286f,
    },
    {   /* [1049] */
        /* x, y, z */  2022.5935f,                   0.0f, 4032.3965f,
    },
    {   /* [1050] */
        /* x, y, z */  2027.2517f,                   0.0f, 4029.1982f,
    },
    {   /* [1051] */
        /* x, y, z */  1983.8738f,                   0.0f, 3962.4312f,
    },
    {   /* [1052] */
        /* x, y, z */  1879.6829f,                   0.0f, 3813.3486f,
    },
    {   /* [1053] */
        /* x, y, z */  1884.0652f,                   0.0f, 3802.3513f,
    },
    {   /* [1054] */
        /* x, y, z */  2035.0118f,                   0.0f, 4066.6655f,
    },
    {   /* [1055] */
        /* x, y, z */  2028.4912f,                   0.0f, 4070.8267f,
    },
    {   /* [1056] */
        /* x, y, z */   2023.625f,                   0.0f, 4073.9321f,
    },
    {   /* [1057] */
        /* x, y, z */  1983.6129f,                   0.0f, 3987.3447f,
    },
    {   /* [1058] */
        /* x, y, z */  1977.0162f,                   0.0f,  3991.625f,
    },
    {   /* [1059] */
        /* x, y, z */  1972.1445f,                   0.0f, 3994.7861f,
    },
    {   /* [1060] */
        /* x, y, z */  1978.9741f,                   0.0f, 3965.7021f,
    },
    {   /* [1061] */
        /* x, y, z */  1975.7537f,                   0.0f,  3960.755f,
    },
    {   /* [1062] */
        /* x, y, z */  1966.7767f,                   0.0f,  3946.964f,
    },
    {   /* [1063] */
        /* x, y, z */   2066.809f,                   0.0f,  3690.237f,
    },
    {   /* [1064] */
        /* x, y, z */  2103.8306f,                   0.0f, 3668.3005f,
    },
    {   /* [1065] */
        /* x, y, z */   2061.012f,     5.21885e-10f, 3705.2742f,
    },
    {   /* [1066] */
        /* x, y, z */  2053.1487f,    4.992536e-10f,  3692.264f,
    },
    {   /* [1067] */
        /* x, y, z */  2050.4895f,     7.00552e-10f, 3700.3154f,
    },
    {   /* [1068] */
        /* x, y, z */  2052.9517f,    7.105096e-10f,  3704.286f,
    },
    {   /* [1069] */
        /* x, y, z */  2056.0205f,    7.226291e-10f, 3709.2344f,
    },
    {   /* [1070] */
        /* x, y, z */  2047.7028f,    6.898252e-10f, 3695.8213f,
    },
    {   /* [1071] */
        /* x, y, z */  2062.1433f,   7.4689005e-10f, 3719.1084f,
    },
    {   /* [1072] */
        /* x, y, z */  2045.4901f,   6.7179506e-10f, 3703.5808f,
    },
    {   /* [1073] */
        /* x, y, z */  2047.9381f,   6.8231254e-10f, 3707.5354f,
    },
    {   /* [1074] */
        /* x, y, z */   2051.018f,   6.9392336e-10f, 3712.5105f,
    },
    {   /* [1075] */
        /* x, y, z */  2042.6971f,   6.6255457e-10f, 3699.0693f,
    },
    {   /* [1076] */
        /* x, y, z */  2059.1638f,   7.3508427e-10f, 3714.3035f,
    },
    {   /* [1077] */
        /* x, y, z */  2064.4124f,   3.2501843e-10f, 3710.9001f,
    },
    {   /* [1078] */
        /* x, y, z */   2075.608f,                   0.0f, 3703.6401f,
    },
    {   /* [1079] */
        /* x, y, z */   2131.982f,    2.614555e-10f, 3663.2883f,
    },
    {   /* [1080] */
        /* x, y, z */  2106.4019f,                   0.0f,  3657.417f,
    },
    {   /* [1081] */
        /* x, y, z */  2080.0864f,                   0.0f,  4184.658f,
    },
    {   /* [1082] */
        /* x, y, z */  2187.8662f,                   0.0f,  4336.397f,
    },
    {   /* [1083] */
        /* x, y, z */  2328.8262f,    2.954403e-10f, 3513.4626f,
    },
    {   /* [1084] */
        /* x, y, z */  2323.8276f,   2.9624897e-10f, 3516.7014f,
    },
    {   /* [1085] */
        /* x, y, z */  2338.6228f,   8.2480556e-10f, 3539.7925f,
    },
    {   /* [1086] */
        /* x, y, z */  2332.4724f,    6.050817e-10f, 3530.1934f,
    },
    {   /* [1087] */
        /* x, y, z */  2337.6318f,    6.160236e-10f,  3526.989f,
    },
    {   /* [1088] */
        /* x, y, z */   2330.085f,     4.88648e-10f, 3526.3809f,
    },
    {   /* [1089] */
        /* x, y, z */   2335.156f,    4.941501e-10f,  3523.121f,
    },
    {   /* [1090] */
        /* x, y, z */  2326.7046f,   3.9902534e-10f, 3521.1914f,
    },
    {   /* [1091] */
        /* x, y, z */  2331.7424f,   4.0160983e-10f, 3517.9424f,
    },
    {   /* [1092] */
        /* x, y, z */  2335.5737f,    2.943487e-10f, 3509.0908f,
    },
    {   /* [1093] */
        /* x, y, z */  2379.1592f,      4.5059e-10f, 3495.8765f,
    },
    {   /* [1094] */
        /* x, y, z */  2542.7998f,    1.926002e-10f,  3390.679f,
    },
    {   /* [1095] */
        /* x, y, z */  2381.8997f,     5.13508e-10f,  3500.042f,
    },
    {   /* [1096] */
        /* x, y, z */  2344.1558f,   1.5662399e-10f, 3523.0176f,
    },
    {   /* [1097] */
        /* x, y, z */   2341.901f,   2.0680256e-10f, 3519.2178f,
    },
    {   /* [1098] */
        /* x, y, z */  2375.6113f,     3.69137e-10f,  3490.484f,
    },
    {   /* [1099] */
        /* x, y, z */   2538.447f,   1.5176405e-10f,  3384.071f,
    },
    {   /* [1100] */
        /* x, y, z */  2533.3296f,   1.5859526e-10f, 3387.4153f,
    },
    {   /* [1101] */
        /* x, y, z */   2530.111f,    1.270697e-10f, 3382.5366f,
    },
    {   /* [1102] */
        /* x, y, z */  2537.6619f,   2.0070043e-10f,  3393.982f,
    },
    {   /* [1103] */
        /* x, y, z */   2552.008f,    2.591579e-10f,  3400.979f,
    },
    {   /* [1104] */
        /* x, y, z */   2537.104f,   1.1959805e-10f, 3377.9658f,
    },
    {   /* [1105] */
        /* x, y, z */  2548.9106f,   2.3015483e-10f, 3396.1965f,
    },
    {   /* [1106] */
        /* x, y, z */  2560.2896f,   2.0684093e-10f,  3388.777f,
    },
    {   /* [1107] */
        /* x, y, z */  2547.1785f,   2.3367797e-10f,  3397.326f,
    },
    {   /* [1108] */
        /* x, y, z */  2544.5955f,   1.8974734e-10f, 3389.5334f,
    },
    {   /* [1109] */
        /* x, y, z */  2517.4087f,   2.3263093e-10f,  3407.002f,
    },
    {   /* [1110] */
        /* x, y, z */  2513.2004f,   1.8546617e-10f, 3400.5696f,
    },
    {   /* [1111] */
        /* x, y, z */  2510.0017f,   1.4855611e-10f, 3395.6804f,
    },
    {   /* [1112] */
        /* x, y, z */  2705.4604f,                   0.0f, 3265.5442f,
    },
    {   /* [1113] */
        /* x, y, z */  2713.1416f,                   0.0f, 3277.2563f,
    },
    {   /* [1114] */
        /* x, y, z */   2700.419f,                   0.0f, 3269.0522f,
    },
    {   /* [1115] */
        /* x, y, z */  2708.1238f,                   0.0f, 3280.6094f,
    },
    {   /* [1116] */
        /* x, y, z */  2708.7275f,                   0.0f, 3270.5256f,
    },
    {   /* [1117] */
        /* x, y, z */   2703.692f,                   0.0f, 3273.9617f,
    },
    {   /* [1118] */
        /* x, y, z */   2710.235f,                   0.0f, 3245.2568f,
    },
    {   /* [1119] */
        /* x, y, z */  2724.7563f,                   0.0f,  3238.803f,
    },
    {   /* [1120] */
        /* x, y, z */  2711.2368f,                   0.0f,  3260.523f,
    },
    {   /* [1121] */
        /* x, y, z */  2719.1108f,                   0.0f,  3272.735f,
    },
    {   /* [1122] */
        /* x, y, z */  2723.2173f,                   0.0f, 3279.1038f,
    },
    {   /* [1123] */
        /* x, y, z */  2717.2307f,                   0.0f, 3283.4917f,
    },
    {   /* [1124] */
        /* x, y, z */   2748.858f,                   0.0f, 3260.3103f,
    },
    {   /* [1125] */
        /* x, y, z */    2722.38f,                   0.0f, 3233.4653f,
    },
    {   /* [1126] */
        /* x, y, z */   2707.816f,                   0.0f, 3239.8267f,
    },
    {   /* [1127] */
        /* x, y, z */  2691.0918f,                   0.0f, 3291.9905f,
    },
    {   /* [1128] */
        /* x, y, z */  2686.9873f,                   0.0f, 3285.4917f,
    },
    {   /* [1129] */
        /* x, y, z */   2683.875f,                   0.0f,  3280.564f,
    },
    {   /* [1130] */
        /* x, y, z */  2739.8496f,                   0.0f, 3247.3318f,
    },
    {   /* [1131] */
        /* x, y, z */     2777.9f,                   0.0f, 3218.7378f,
    },
    {   /* [1132] */
        /* x, y, z */  2792.7651f,    1.7958637e-9f, 3203.1104f,
    },
    {   /* [1133] */
        /* x, y, z */  2796.1797f,    1.7958637e-9f, 3206.5247f,
    },
    {   /* [1134] */
        /* x, y, z */  2823.9575f,   2.4406363e-10f, 3167.3489f,
    },
    {   /* [1135] */
        /* x, y, z */    2848.99f,                   0.0f, 3150.3281f,
    },
    {   /* [1136] */
        /* x, y, z */  2834.6267f,   8.284806e-11f, 3172.0725f,
    },
    {   /* [1137] */
        /* x, y, z */  2830.7168f,   1.5565205e-10f, 3156.6663f,
    },
    {   /* [1138] */
        /* x, y, z */  2826.2292f,                   0.0f, 3138.9836f,
    },
    {   /* [1139] */
        /* x, y, z */   2825.541f,  1.14975994e-10f, 3185.8271f,
    },
    {   /* [1140] */
        /* x, y, z */  2816.4026f,   3.4466408e-10f, 3179.0334f,
    },
    {   /* [1141] */
        /* x, y, z */  2827.5066f,   1.0802592e-10f, 3182.8516f,
    },
    {   /* [1142] */
        /* x, y, z */  2818.1814f,   3.2097927e-10f, 3176.2825f,
    },
    {   /* [1143] */
        /* x, y, z */  2808.7244f,   4.4709692e-10f, 3173.3252f,
    },
    {   /* [1144] */
        /* x, y, z */  2814.2422f,   3.9101858e-10f, 3177.5017f,
    },
    {   /* [1145] */
        /* x, y, z */  2821.4119f,    2.187584e-10f, 3182.7576f,
    },
    {   /* [1146] */
        /* x, y, z */  2807.8984f,   3.3037253e-10f, 3169.0388f,
    },
    {   /* [1147] */
        /* x, y, z */    2802.18f,    1.2314586e-9f,  3193.451f,
    },
    {   /* [1148] */
        /* x, y, z */  2804.5103f,    1.1980618e-9f,    3195.2f,
    },
    {   /* [1149] */
        /* x, y, z */  2809.1704f,    1.1285006e-9f,  3198.781f,
    },
    {   /* [1150] */
        /* x, y, z */  2796.7524f,    1.2692919e-9f, 3189.2388f,
    },
    {   /* [1151] */
        /* x, y, z */  2530.9814f,                   0.0f, 3368.5361f,
    },
    {   /* [1152] */
        /* x, y, z */  2540.9714f,                   0.0f,  3362.254f,
    },
    {   /* [1153] */
        /* x, y, z */   2341.711f,                   0.0f, 3491.8247f,
    },
    {   /* [1154] */
        /* x, y, z */  2355.2146f,                   0.0f, 3483.4304f,
    },
    {   /* [1155] */
        /* x, y, z */   786.6788f,                   0.0f, 1937.2173f,
    },
    {   /* [1156] */
        /* x, y, z */  780.58636f,                   0.0f, 1937.2173f,
    },
    {   /* [1157] */
        /* x, y, z */   741.0788f,                   0.0f, 1937.2173f,
    },
    {   /* [1158] */
        /* x, y, z */   747.1864f,                   0.0f, 1937.2173f,
    },
    {   /* [1159] */
        /* x, y, z */   784.8708f,   8.853655e-11f, 1843.6777f,
    },
    {   /* [1160] */
        /* x, y, z */  769.67926f,                   0.0f, 1807.5074f,
    },
    {   /* [1161] */
        /* x, y, z */   773.7604f,   1.2263099e-10f, 1843.6676f,
    },
    {   /* [1162] */
        /* x, y, z */   772.7788f,   9.313607e-11f, 1834.9705f,
    },
    {   /* [1163] */
        /* x, y, z */  764.40845f,  1.13754534e-10f, 1835.0967f,
    },
    {   /* [1164] */
        /* x, y, z */   750.7422f,   1.4735599e-10f, 1835.4183f,
    },
    {   /* [1165] */
        /* x, y, z */  770.51556f,                   0.0f, 1627.8547f,
    },
    {   /* [1166] */
        /* x, y, z */  752.37744f,                   0.0f, 1627.9646f,
    },
    {   /* [1167] */
        /* x, y, z */  762.35425f,                   0.0f, 1627.9042f,
    },
    {   /* [1168] */
        /* x, y, z */   759.1164f,                   0.0f, 1627.9337f,
    },
    {   /* [1169] */
        /* x, y, z */  777.41364f,                   0.0f, 1594.5824f,
    },
    {   /* [1170] */
        /* x, y, z */   776.4675f,                   0.0f, 1598.0159f,
    },
    {   /* [1171] */
        /* x, y, z */  773.20935f,                   0.0f, 1613.7548f,
    },
    {   /* [1172] */
        /* x, y, z */   759.8488f,                   0.0f, 1621.8276f,
    },
    {   /* [1173] */
        /* x, y, z */    762.913f,                   0.0f, 1621.8276f,
    },
    {   /* [1174] */
        /* x, y, z */  752.91437f,                   0.0f, 1621.8276f,
    },
    {   /* [1175] */
        /* x, y, z */  771.50507f,                   0.0f, 1621.8276f,
    },
    {   /* [1176] */
        /* x, y, z */  784.43726f,                   0.0f, 1621.8276f,
    },
    {   /* [1177] */
        /* x, y, z */   650.3641f,                   0.0f, 1607.6183f,
    },
    {   /* [1178] */
        /* x, y, z */  646.20917f,                   0.0f, 1617.5217f,
    },
    {   /* [1179] */
        /* x, y, z */  647.60504f,                   0.0f, 1613.9518f,
    },
    {   /* [1180] */
        /* x, y, z */   594.9632f,                   0.0f, 1606.5566f,
    },
    {   /* [1181] */
        /* x, y, z */   641.4004f,                   0.0f, 1613.8252f,
    },
    {   /* [1182] */
        /* x, y, z */   639.9303f,                   0.0f, 1617.5256f,
    },
    {   /* [1183] */
        /* x, y, z */  643.97626f,                   0.0f, 1607.6183f,
    },
    {   /* [1184] */
        /* x, y, z */   646.2896f,                   0.0f, 1601.9536f,
    },
    {   /* [1185] */
        /* x, y, z */   593.2355f,                   0.0f, 1599.6228f,
    },
    {   /* [1186] */
        /* x, y, z */   588.6606f,                   0.0f, 1610.5055f,
    },
    {   /* [1187] */
        /* x, y, z */   587.7817f,                   0.0f, 1597.3076f,
    },
    {   /* [1188] */
        /* x, y, z */   583.1696f,                   0.0f, 1608.1743f,
    },
    {   /* [1189] */
        /* x, y, z */  735.79846f,                   0.0f, 1813.5027f,
    },
    {   /* [1190] */
        /* x, y, z */   731.0065f,                   0.0f, 1835.5024f,
    },
    {   /* [1191] */
        /* x, y, z */  761.48596f,                   0.0f, 1603.6821f,
    },
    {   /* [1192] */
        /* x, y, z */  760.43365f,                   0.0f, 1613.7548f,
    },
    {   /* [1193] */
        /* x, y, z */   637.1987f,                   0.0f, 1613.2766f,
    },
    {   /* [1194] */
        /* x, y, z */   640.4506f,                   0.0f, 1605.4669f,
    },
    {   /* [1195] */
        /* x, y, z */  588.21466f,                   0.0f, 1622.5094f,
    },
    {   /* [1196] */
        /* x, y, z */  633.41455f,                   0.0f, 1622.5094f,
    },
    {   /* [1197] */
        /* x, y, z */   635.7149f,                   0.0f, 1616.9485f,
    },
    {   /* [1198] */
        /* x, y, z */  593.03906f,                   0.0f,  1611.105f,
    },
    {   /* [1199] */
        /* x, y, z */    676.861f,                   0.0f, 1404.5281f,
    },
    {   /* [1200] */
        /* x, y, z */   682.3144f,                   0.0f,  1406.817f,
    },
    {   /* [1201] */
        /* x, y, z */   737.1192f,                   0.0f, 1303.4163f,
    },
    {   /* [1202] */
        /* x, y, z */  703.73474f,                   0.0f, 1338.0525f,
    },
    {   /* [1203] */
        /* x, y, z */  724.30133f,                   0.0f, 1346.4799f,
    },
    {   /* [1204] */
        /* x, y, z */  706.02814f,                   0.0f, 1332.3794f,
    },
    {   /* [1205] */
        /* x, y, z */    726.708f,                   0.0f, 1340.7063f,
    },
    {   /* [1206] */
        /* x, y, z */   744.6178f,                   0.0f, 1347.9177f,
    },
    {   /* [1207] */
        /* x, y, z */   716.7143f,                   0.0f, 1336.6823f,
    },
    {   /* [1208] */
        /* x, y, z */   714.3478f,                   0.0f, 1342.4012f,
    },
    {   /* [1209] */
        /* x, y, z */   710.8725f,                   0.0f,   1334.33f,
    },
    {   /* [1210] */
        /* x, y, z */   708.5954f,                   0.0f, 1340.0442f,
    },
    {   /* [1211] */
        /* x, y, z */  735.62146f,                   0.0f, 1337.2319f,
    },
    {   /* [1212] */
        /* x, y, z */   720.4026f,                   0.0f,  1330.612f,
    },
    {   /* [1213] */
        /* x, y, z */  737.10504f,                   0.0f,  1303.411f,
    },
    {   /* [1214] */
        /* x, y, z */  716.68304f,                   0.0f, 1336.6697f,
    },
    {   /* [1215] */
        /* x, y, z */    710.811f,                   0.0f, 1334.3052f,
    },
    {   /* [1216] */
        /* x, y, z */   734.5145f,                   0.0f, 1307.6299f,
    },
    {   /* [1217] */
        /* x, y, z */   761.0626f,                   0.0f,  1304.787f,
    },
    {   /* [1218] */
        /* x, y, z */   722.5297f,                   0.0f, 1289.1094f,
    },
    {   /* [1219] */
        /* x, y, z */  781.03296f,                   0.0f, 1338.9185f,
    },
    {   /* [1220] */
        /* x, y, z */  778.49744f,                   0.0f, 1354.2723f,
    },
    {   /* [1221] */
        /* x, y, z */   782.1843f,                   0.0f, 1331.9464f,
    },
    {   /* [1222] */
        /* x, y, z */    783.155f,                   0.0f, 1326.0682f,
    },
    {   /* [1223] */
        /* x, y, z */    805.606f,                   0.0f, 1341.0879f,
    },
    {   /* [1224] */
        /* x, y, z */  1038.9907f,                   0.0f, 703.33563f,
    },
    {   /* [1225] */
        /* x, y, z */  1049.9078f,                   0.0f, 711.58844f,
    },
    {   /* [1226] */
        /* x, y, z */  1043.4456f,                   0.0f,  706.7033f,
    },
    {   /* [1227] */
        /* x, y, z */  1047.0491f,                   0.0f,  701.3576f,
    },
    {   /* [1228] */
        /* x, y, z */  1069.9603f,                   0.0f, 695.66425f,
    },
    {   /* [1229] */
        /* x, y, z */  1061.4526f,                   0.0f, 708.19794f,
    },
    {   /* [1230] */
        /* x, y, z */  1059.7238f,                   0.0f,  710.7449f,
    },
    {   /* [1231] */
        /* x, y, z */  1044.2689f,                   0.0f,  695.5453f,
    },
    {   /* [1232] */
        /* x, y, z */  1055.2367f,                   0.0f, 703.62103f,
    },
    {   /* [1233] */
        /* x, y, z */  1063.4955f,                   0.0f,  690.9852f,
    },
    {   /* [1234] */
        /* x, y, z */   1105.206f,                   0.0f, 629.41345f,
    },
    {   /* [1235] */
        /* x, y, z */  1094.3448f,                   0.0f, 621.71436f,
    },
    {   /* [1236] */
        /* x, y, z */  1098.9652f,                   0.0f, 624.98956f,
    },
    {   /* [1237] */
        /* x, y, z */  1102.2927f,                   0.0f,  620.0802f,
    },
    {   /* [1238] */
        /* x, y, z */  1100.2214f,                   0.0f, 613.04944f,
    },
    {   /* [1239] */
        /* x, y, z */  1096.7961f,                   0.0f,  610.6601f,
    },
    {   /* [1240] */
        /* x, y, z */  1096.7781f,                   0.0f,  610.6475f,
    },
    {   /* [1241] */
        /* x, y, z */  1111.1567f,                   0.0f,  620.6771f,
    },
    {   /* [1242] */
        /* x, y, z */  1119.9993f,                   0.0f, 607.54346f,
    },
    {   /* [1243] */
        /* x, y, z */   1108.568f,                   0.0f,  624.5222f,
    },
    {   /* [1244] */
        /* x, y, z */  1126.4376f,                   0.0f,  612.1308f,
    },
    {   /* [1245] */
        /* x, y, z */  1117.5704f,                   0.0f,  625.1509f,
    },
    {   /* [1246] */
        /* x, y, z */  1114.9312f,                   0.0f,  629.0265f,
    },
    {   /* [1247] */
        /* x, y, z */  1170.2535f,                   0.0f, 529.15845f,
    },
    {   /* [1248] */
        /* x, y, z */   1157.121f,                   0.0f, 525.95807f,
    },
    {   /* [1249] */
        /* x, y, z */  1172.5789f,                   0.0f, 523.61993f,
    },
    {   /* [1250] */
        /* x, y, z */   1159.579f,                   0.0f, 520.35565f,
    },
    {   /* [1251] */
        /* x, y, z */  1186.0784f,                   0.0f, 527.00964f,
    },
    {   /* [1252] */
        /* x, y, z */  1166.3373f,                   0.0f,  522.0742f,
    },
    {   /* [1253] */
        /* x, y, z */  1164.0369f,                   0.0f, 527.67523f,
    },
    {   /* [1254] */
        /* x, y, z */  1189.9888f,                   0.0f, 511.08136f,
    },
    {   /* [1255] */
        /* x, y, z */  1171.9673f,                   0.0f,  498.5664f,
    },
    {   /* [1256] */
        /* x, y, z */  1170.3668f,                   0.0f, 503.74988f,
    },
    {   /* [1257] */
        /* x, y, z */  1178.6407f,                   0.0f,  503.2007f,
    },
    {   /* [1258] */
        /* x, y, z */   1193.852f,                   0.0f,  496.3844f,
    },
    {   /* [1259] */
        /* x, y, z */    1167.97f,                   0.0f,  516.6589f,
    },
    {   /* [1260] */
        /* x, y, z */  1174.2507f,                   0.0f, 518.02893f,
    },
    {   /* [1261] */
        /* x, y, z */   1187.489f,                   0.0f,  521.0326f,
    },
    {   /* [1262] */
        /* x, y, z */  1158.0162f,                   0.0f, 514.34546f,
    },
    {   /* [1263] */
        /* x, y, z */  1147.4518f,                   0.0f, 473.96368f,
    },
    {   /* [1264] */
        /* x, y, z */  1141.0045f,                   0.0f,  482.7136f,
    },
    {   /* [1265] */
        /* x, y, z */  1137.8212f,                   0.0f, 487.03378f,
    },
    {   /* [1266] */
        /* x, y, z */  1136.4874f,                   0.0f, 479.25177f,
    },
    {   /* [1267] */
        /* x, y, z */  1139.4824f,                   0.0f,  475.1885f,
    },
    {   /* [1268] */
        /* x, y, z */   1144.096f,                   0.0f, 478.51807f,
    },
    {   /* [1269] */
        /* x, y, z */  1126.2411f,                   0.0f, 465.63226f,
    },
    {   /* [1270] */
        /* x, y, z */  1002.2825f,                   0.0f, 382.06863f,
    },
    {   /* [1271] */
        /* x, y, z */  1002.2825f,                   0.0f, 395.69788f,
    },
    {   /* [1272] */
        /* x, y, z */   996.2884f,                   0.0f, 364.14044f,
    },
    {   /* [1273] */
        /* x, y, z */   996.2884f,                   0.0f, 377.72293f,
    },
    {   /* [1274] */
        /* x, y, z */   996.2884f,                   0.0f,  391.3379f,
    },
    {   /* [1275] */
        /* x, y, z */   990.7547f,                   0.0f, 377.37332f,
    },
    {   /* [1276] */
        /* x, y, z */   996.2884f,                   0.0f, 381.63004f,
    },
    {   /* [1277] */
        /* x, y, z */  1002.2825f,                   0.0f, 386.24084f,
    },
    {   /* [1278] */
        /* x, y, z */  948.18604f,                   0.0f, 351.13928f,
    },
    {   /* [1279] */
        /* x, y, z */   990.6505f,                   0.0f, 370.31696f,
    },
    {   /* [1280] */
        /* x, y, z */  948.18616f,                   0.0f, 351.14365f,
    },
    {   /* [1281] */
        /* x, y, z */   715.4002f,                   0.0f, 322.72818f,
    },
    {   /* [1282] */
        /* x, y, z */   716.1356f,                   0.0f, 317.26065f,
    },
    {   /* [1283] */
        /* x, y, z */   714.6168f,                   0.0f, 328.55252f,
    },
    {   /* [1284] */
        /* x, y, z */  709.30896f,                   0.0f,  321.8392f,
    },
    {   /* [1285] */
        /* x, y, z */   710.1181f,                   0.0f, 316.36972f,
    },
    {   /* [1286] */
        /* x, y, z */  708.44586f,                   0.0f, 327.67377f,
    },
    {   /* [1287] */
        /* x, y, z */   711.6677f,                   0.0f, 305.89407f,
    },
    {   /* [1288] */
        /* x, y, z */  698.51556f,                   0.0f, 314.65192f,
    },
    {   /* [1289] */
        /* x, y, z */  696.65106f,                   0.0f,  325.9942f,
    },
    {   /* [1290] */
        /* x, y, z */   700.2226f,                   0.0f, 304.26746f,
    },
    {   /* [1291] */
        /* x, y, z */  696.64996f,                   0.0f, 326.00104f,
    },
    {   /* [1292] */
        /* x, y, z */  688.17535f,                   0.0f, 313.15347f,
    },
    {   /* [1293] */
        /* x, y, z */   687.3273f,                   0.0f,  318.6516f,
    },
    {   /* [1294] */
        /* x, y, z */   689.7741f,                   0.0f, 302.78928f,
    },
    {   /* [1295] */
        /* x, y, z */   687.6094f,                   0.0f, 336.13324f,
    },
    {   /* [1296] */
        /* x, y, z */   694.9738f,                   0.0f,  337.0774f,
    },
    {   /* [1297] */
        /* x, y, z */   964.1628f,                   0.0f, 922.35254f,
    },
    {   /* [1298] */
        /* x, y, z */   951.2205f,                   0.0f,  917.6592f,
    },
    {   /* [1299] */
        /* x, y, z */  943.87695f,                   0.0f, 914.99615f,
    },
    {   /* [1300] */
        /* x, y, z */   938.3974f,                   0.0f, 913.00903f,
    },
    {   /* [1301] */
        /* x, y, z */  873.21704f,                   0.0f, 1172.2236f,
    },
    {   /* [1302] */
        /* x, y, z */  860.18024f,                   0.0f, 1167.4829f,
    },
    {   /* [1303] */
        /* x, y, z */   852.8312f,                   0.0f, 1164.8105f,
    },
    {   /* [1304] */
        /* x, y, z */   847.4554f,                   0.0f, 1162.8557f,
    },
    {   /* [1305] */
        /* x, y, z */   990.8666f,                   0.0f,  389.1859f,
    },
    {   /* [1306] */
        /* x, y, z */   953.3169f,                   0.0f, 390.45953f,
    },
    {   /* [1307] */
        /* x, y, z */   990.9087f,                   0.0f,  404.3824f,
    },
    {   /* [1308] */
        /* x, y, z */  1074.1996f,                   0.0f, 545.88855f,
    },
    {   /* [1309] */
        /* x, y, z */  1083.7168f,                   0.0f, 552.87897f,
    },
    {   /* [1310] */
        /* x, y, z */  1035.9513f,                   0.0f, 732.01117f,
    },
    {   /* [1311] */
        /* x, y, z */  1025.0802f,                   0.0f,  723.8577f,
    },
    {   /* [1312] */
        /* x, y, z */  1029.6138f,                   0.0f, 727.25793f,
    },
    {   /* [1313] */
        /* x, y, z */  1091.1366f,                   0.0f, 650.18225f,
    },
    {   /* [1314] */
        /* x, y, z */   1084.941f,                   0.0f, 645.74365f,
    },
    {   /* [1315] */
        /* x, y, z */   1080.302f,                   0.0f, 642.42017f,
    },
    {   /* [1316] */
        /* x, y, z */  1155.8849f,                   0.0f,  554.5668f,
    },
    {   /* [1317] */
        /* x, y, z */  1149.5991f,                   0.0f, 550.25116f,
    },
    {   /* [1318] */
        /* x, y, z */  1144.9683f,                   0.0f,  547.0717f,
    },
    {   /* [1319] */
        /* x, y, z */   966.3039f,                   0.0f,  826.3428f,
    },
    {   /* [1320] */
        /* x, y, z */   961.9176f,                   0.0f,  839.2187f,
    },
    {   /* [1321] */
        /* x, y, z */   963.3839f,                   0.0f,  822.7856f,
    },
    {   /* [1322] */
        /* x, y, z */   959.0468f,                   0.0f, 835.79675f,
    },
    {   /* [1323] */
        /* x, y, z */  1036.8898f,                   0.0f, 690.02856f,
    },
    {   /* [1324] */
        /* x, y, z */   1043.357f,                   0.0f,  680.1255f,
    },
    {   /* [1325] */
        /* x, y, z */  1123.8722f,                   0.0f,  497.6087f,
    },
    {   /* [1326] */
        /* x, y, z */  1114.2972f,                   0.0f, 490.69345f,
    },
    {   /* [1327] */
        /* x, y, z */   799.9287f,                   0.0f, 1346.2668f,
    },
    {   /* [1328] */
        /* x, y, z */  3169.4197f,                   0.0f, 3681.6084f,
    },
    {   /* [1329] */
        /* x, y, z */  3175.9023f,           0.018167952f, 3691.1272f,
    },
    {   /* [1330] */
        /* x, y, z */  3178.1626f,           0.011260607f, 3694.4531f,
    },
    {   /* [1331] */
        /* x, y, z */   3181.833f,          0.0060936743f, 3699.8357f,
    },
    {   /* [1332] */
        /* x, y, z */   3184.843f,                   0.0f, 3704.2554f,
    },
    {   /* [1333] */
        /* x, y, z */   2847.466f,                   0.0f,  4559.184f,
    },
    {   /* [1334] */
        /* x, y, z */  2204.0168f,  1.14313184e-10f,  4358.462f,
    },
    {   /* [1335] */
        /* x, y, z */  2239.4907f,    1.565347e-10f, 4346.6777f,
    },
    {   /* [1336] */
        /* x, y, z */   2057.297f,   7.1806333e-10f, 3722.2532f,
    },
    {   /* [1337] */
        /* x, y, z */  2545.3596f,   2.7461355e-10f, 3405.3247f,
    },
    {   /* [1338] */
        /* x, y, z */  2715.8179f,                   0.0f, 3292.0366f,
    },
    {   /* [1339] */
        /* x, y, z */   783.9219f,                   0.0f, 1627.7145f,
    },
    {   /* [1340] */
        /* x, y, z */   652.6307f,                   0.0f, 1601.9535f,
    },
    {   /* [1341] */
        /* x, y, z */  724.50336f,                   0.0f,  1298.746f,
    },
    {   /* [1342] */
        /* x, y, z */  709.42786f,                   0.0f, 1325.8383f,
    },
    {   /* [1343] */
        /* x, y, z */  742.34247f,                   0.0f, 1353.5481f,
    },
    {   /* [1344] */
        /* x, y, z */  1060.3428f,                   0.0f, 719.35376f,
    },
    {   /* [1345] */
        /* x, y, z */  1116.2697f,                   0.0f, 637.05835f,
    },
    {   /* [1346] */
        /* x, y, z */  1183.7773f,                   0.0f, 532.53345f,
    },
    {   /* [1347] */
        /* x, y, z */ 1002.27606f,                   0.0f,  368.4906f,
    },
    {   /* [1348] */
        /* x, y, z */  1028.2268f,                   0.0f, 400.87823f,
    },
    {   /* [1349] */
        /* x, y, z */  1025.3652f,                   0.0f, 405.19125f,
    },
    {   /* [1350] */
        /* x, y, z */ 1022.10004f,                   0.0f, 410.11273f,
    },
    {   /* [1351] */
        /* x, y, z */   740.0748f,                   0.0f,  320.6797f,
    },
    {   /* [1352] */
        /* x, y, z */    739.476f,                   0.0f, 326.11478f,
    },
    {   /* [1353] */
        /* x, y, z */  738.83276f,                   0.0f, 331.95337f,
    },
    {   /* [1354] */
        /* x, y, z */   739.4729f,                   0.0f, 326.14346f,
    },
    {   /* [1355] */
        /* x, y, z */   4048.744f,   2.1282898e-10f, 2844.9053f,
    },
    {   /* [1356] */
        /* x, y, z */  4043.9639f,   2.6504982e-10f, 2847.8867f,
    },
    {   /* [1357] */
        /* x, y, z */  4037.8376f,   3.3199232e-10f, 2851.7083f,
    },
    {   /* [1358] */
        /* x, y, z */  4136.0894f,                   0.0f, 3063.8906f,
    },
    {   /* [1359] */
        /* x, y, z */  4139.4717f,                   0.0f, 3069.4473f,
    },
    {   /* [1360] */
        /* x, y, z */  4142.6963f,                   0.0f, 3074.7444f,
    },
    {   /* [1361] */
        /* x, y, z */  625.99133f,                   0.0f, 1582.3226f,
    },
    {   /* [1362] */
        /* x, y, z */  604.92206f,                   0.0f, 1582.4786f,
    },
    {   /* [1363] */
        /* x, y, z */   611.1903f,                   0.0f, 1582.4323f,
    },
    {   /* [1364] */
        /* x, y, z */   616.6769f,                   0.0f, 1582.3916f,
    },
    {   /* [1365] */
        /* x, y, z */  2638.4446f,                   0.0f,  4090.707f,
    },
    {   /* [1366] */
        /* x, y, z */  2651.3455f,                   0.0f, 4083.0188f,
    },
    {   /* [1367] */
        /* x, y, z */   2646.895f,                   0.0f,  4085.671f,
    },
    {   /* [1368] */
        /* x, y, z */   2656.558f,                   0.0f, 4079.9124f,
    },
    {   /* [1369] */
        /* x, y, z */  2813.7034f,                   0.0f,  3139.428f,
    },
    {   /* [1370] */
        /* x, y, z */  2804.2139f,                   0.0f, 3145.7078f,
    },
    {   /* [1371] */
        /* x, y, z */  2799.4153f,                   0.0f, 3148.8833f,
    },
    {   /* [1372] */
        /* x, y, z */   761.9843f,                   0.0f, 1599.5845f,
    },
    {   /* [1373] */
        /* x, y, z */   762.2994f,                   0.0f, 1331.6333f,
    },
    {   /* [1374] */
        /* x, y, z */  764.79865f,                   0.0f, 1325.1609f,
    },
    {   /* [1375] */
        /* x, y, z */    766.863f,                   0.0f, 1319.8147f,
    },
    {   /* [1376] */
        /* x, y, z */  1153.3439f,                   0.0f, 491.57516f,
    },
    {   /* [1377] */
        /* x, y, z */   1150.233f,                   0.0f, 496.07846f,
    },
    {   /* [1378] */
        /* x, y, z */  1146.9293f,                   0.0f, 500.86093f,
    },
    {   /* [1379] */
        /* x, y, z */  1159.6263f,                   0.0f,  482.4805f,
    },
    {   /* [1380] */
        /* x, y, z */  1156.2039f,                   0.0f, 487.43506f,
    },
    {   /* [1381] */
        /* x, y, z */   637.5993f,                   0.0f,  295.4566f,
    },
    {   /* [1382] */
        /* x, y, z */   636.4633f,                   0.0f, 305.94284f,
    },
    {   /* [1383] */
        /* x, y, z */   635.8674f,                   0.0f, 311.44403f,
    },
    {   /* [1384] */
        /* x, y, z */  635.22864f,                   0.0f, 317.33963f,
    },
    {   /* [1385] */
        /* x, y, z */     2863.5f,                   0.0f,    3897.8f,
    },
    {   /* [1386] */
        /* x, y, z */  3964.5156f,                   0.0f,  2861.201f,
    },
    {   /* [1387] */
        /* x, y, z */   3962.328f,                   0.0f,  2855.972f,
    },
    {   /* [1388] */
        /* x, y, z */  3966.4487f,                   0.0f, 2865.8215f,
    },
    {   /* [1389] */
        /* x, y, z */  3968.9937f,                   0.0f, 2871.9048f,
    },
    {   /* [1390] */
        /* x, y, z */  2232.4854f,   3.6697523e-10f, 4355.8496f,
    },
    {   /* [1391] */
        /* x, y, z */  2228.7112f,   2.2840156e-10f, 4350.2583f,
    },
    {   /* [1392] */
        /* x, y, z */  2210.1475f,    1.595179e-10f, 4356.5415f,
    },
    {   /* [1393] */
        /* x, y, z */   2222.831f,   2.1842825e-10f,  4352.212f,
    },
    {   /* [1394] */
        /* x, y, z */  1886.0575f,                   0.0f, 3841.9375f,
    },
    {   /* [1395] */
        /* x, y, z */  1889.5133f,                   0.0f, 3842.3794f,
    },
    {   /* [1396] */
        /* x, y, z */  1896.0464f,                   0.0f, 3843.2422f,
    },
    {   /* [1397] */
        /* x, y, z */  1903.7572f,                   0.0f, 3844.2493f,
    },
    {   /* [1398] */
        /* x, y, z */  1917.2666f,                   0.0f, 3846.0137f,
    },
    {   /* [1399] */
        /* x, y, z */  1908.8822f,                   0.0f, 3786.7349f,
    },
    {   /* [1400] */
        /* x, y, z */  1914.2362f,                   0.0f, 3792.2473f,
    },
    {   /* [1401] */
        /* x, y, z */  1919.5254f,                   0.0f,  3797.693f,
    },
    {   /* [1402] */
        /* x, y, z */  1929.1161f,                   0.0f, 3807.5674f,
    },
    {   /* [1403] */
        /* x, y, z */   2111.781f,                   0.0f, 3664.7214f,
    },
    {   /* [1404] */
        /* x, y, z */  2115.5154f,                   0.0f, 3669.9695f,
    },
    {   /* [1405] */
        /* x, y, z */  2798.3733f,                   0.0f, 3114.7617f,
    },
    {   /* [1406] */
        /* x, y, z */  2788.3613f,                   0.0f,  3121.175f,
    },
    {   /* [1407] */
        /* x, y, z */  2783.5232f,                   0.0f, 3124.3162f,
    },
    {   /* [1408] */
        /* x, y, z */   599.6381f,              41.27411f,  2326.327f,
    },
    {   /* [1409] */
        /* x, y, z */  600.37897f,             41.280704f, 2331.8645f,
    },
    {   /* [1410] */
        /* x, y, z */   601.3765f,              41.28715f, 2338.2383f,
    },
    {   /* [1411] */
        /* x, y, z */  596.61554f,              41.25346f, 2305.1687f,
    },
    {   /* [1412] */
        /* x, y, z */   598.2027f,               41.2637f,  2316.279f,
    },
    {   /* [1413] */
        /* x, y, z */  564.28296f,              39.78317f,  2349.823f,
    },
    {   /* [1414] */
        /* x, y, z */  561.50116f,              39.77814f, 2342.6377f,
    },
    {   /* [1415] */
        /* x, y, z */   559.4826f,             39.773647f, 2337.4792f,
    },
    {   /* [1416] */
        /* x, y, z */   551.5753f,              39.75855f, 2317.3904f,
    },
    {   /* [1417] */
        /* x, y, z */    555.764f,             39.766026f, 2327.8992f,
    },
    {   /* [1418] */
        /* x, y, z */   524.1867f,             38.265884f, 2359.9333f,
    },
    {   /* [1419] */
        /* x, y, z */  527.80994f,              38.28148f, 2364.2214f,
    },
    {   /* [1420] */
        /* x, y, z */   533.1148f,             38.310524f,  2370.396f,
    },
    {   /* [1421] */
        /* x, y, z */  509.30087f,             36.763683f, 2400.2224f,
    },
    {   /* [1422] */
        /* x, y, z */   502.3075f,             36.755013f,  2396.031f,
    },
    {   /* [1423] */
        /* x, y, z */   497.6738f,             36.753555f, 2393.1724f,
    },
    {   /* [1424] */
        /* x, y, z */  483.40973f,             35.252827f, 2432.1516f,
    },
    {   /* [1425] */
        /* x, y, z */  488.88873f,             35.293068f,  2433.269f,
    },
    {   /* [1426] */
        /* x, y, z */     497.06f,             35.271606f,  2434.909f,
    },
    {   /* [1427] */
        /* x, y, z */    510.688f,             38.226776f, 2344.0454f,
    },
    {   /* [1428] */
        /* x, y, z */    517.667f,             38.244133f, 2352.3777f,
    },
    {   /* [1429] */
        /* x, y, z */  479.96512f,             36.748863f, 2382.2876f,
    },
    {   /* [1430] */
        /* x, y, z */  489.33737f,             36.751297f, 2388.0388f,
    },
    {   /* [1431] */
        /* x, y, z */   462.5828f,              35.22439f, 2427.9373f,
    },
    {   /* [1432] */
        /* x, y, z */  473.46518f,             35.237633f, 2430.1802f,
    },
    {   /* [1433] */
        /* x, y, z */   480.3672f,             33.787186f,  2472.293f,
    },
    {   /* [1434] */
        /* x, y, z */  486.19678f,              33.78665f, 2472.0808f,
    },
    {   /* [1435] */
        /* x, y, z */   494.2465f,             33.789932f, 2471.8167f,
    },
    {   /* [1436] */
        /* x, y, z */  459.23438f,             33.791283f, 2473.3005f,
    },
    {   /* [1437] */
        /* x, y, z */  470.37228f,             33.789326f, 2472.8801f,
    },
    {   /* [1438] */
        /* x, y, z */   489.5716f,             32.274998f, 2512.4612f,
    },
    {   /* [1439] */
        /* x, y, z */   494.4878f,             32.297745f, 2510.1567f,
    },
    {   /* [1440] */
        /* x, y, z */  502.10623f,             32.339073f, 2506.3362f,
    },
    {   /* [1441] */
        /* x, y, z */   470.2909f,             32.202183f, 2521.4006f,
    },
    {   /* [1442] */
        /* x, y, z */  480.30136f,             32.237724f, 2516.7083f,
    },
    {   /* [1443] */
        /* x, y, z */   510.5861f,             30.764729f, 2546.8208f,
    },
    {   /* [1444] */
        /* x, y, z */   514.9984f,             30.766502f, 2543.4973f,
    },
    {   /* [1445] */
        /* x, y, z */   521.5651f,             30.775576f, 2538.6729f,
    },
    {   /* [1446] */
        /* x, y, z */   493.6939f,             30.758993f,  2559.664f,
    },
    {   /* [1447] */
        /* x, y, z */  502.59375f,             30.761795f, 2552.9602f,
    },
    {   /* [1448] */
        /* x, y, z */   547.7981f,             29.529562f, 2563.6748f,
    },
    {   /* [1449] */
        /* x, y, z */  543.40656f,             29.511503f,    2570.7f,
    },
    {   /* [1450] */
        /* x, y, z */   540.3779f,             29.504276f,  2575.342f,
    },
    {   /* [1451] */
        /* x, y, z */  528.73395f,              29.48174f,  2592.867f,
    },
    {   /* [1452] */
        /* x, y, z */  534.73755f,             29.492704f, 2583.6653f,
    },
    {   /* [1453] */
        /* x, y, z */   583.5242f,              28.51103f, 2578.4346f,
    },
    {   /* [1454] */
        /* x, y, z */    581.372f,             28.500574f,  2586.919f,
    },
    {   /* [1455] */
        /* x, y, z */  579.96606f,             28.494722f, 2592.2712f,
    },
    {   /* [1456] */
        /* x, y, z */    574.595f,              28.47833f,  2612.509f,
    },
    {   /* [1457] */
        /* x, y, z */  577.41614f,             28.486324f, 2601.7688f,
    },
    {   /* [1458] */
        /* x, y, z */  621.33575f,             27.274475f, 2595.5198f,
    },
    {   /* [1459] */
        /* x, y, z */   620.8877f,             27.303495f, 2589.9727f,
    },
    {   /* [1460] */
        /* x, y, z */  620.23456f,             27.324266f, 2581.6067f,
    },
    {   /* [1461] */
        /* x, y, z */   622.9357f,             27.217937f,  2616.519f,
    },
    {   /* [1462] */
        /* x, y, z */  622.04517f,              27.24564f, 2605.4934f,
    },
    {   /* [1463] */
        /* x, y, z */  662.20056f,             25.771818f, 2586.6353f,
    },
    {   /* [1464] */
        /* x, y, z */   660.4574f,             25.777569f, 2581.3276f,
    },
    {   /* [1465] */
        /* x, y, z */   657.8974f,             25.788357f,  2573.397f,
    },
    {   /* [1466] */
        /* x, y, z */   668.8412f,             25.754147f, 2606.7786f,
    },
    {   /* [1467] */
        /* x, y, z */  665.35376f,             25.762812f,   2596.16f,
    },
    {   /* [1468] */
        /* x, y, z */    700.285f,             24.230854f, 2565.6562f,
    },
    {   /* [1469] */
        /* x, y, z */  697.05493f,              24.24291f, 2561.2607f,
    },
    {   /* [1470] */
        /* x, y, z */   692.2893f,             24.264627f,  2554.718f,
    },
    {   /* [1471] */
        /* x, y, z */   712.7969f,             24.194782f, 2582.5786f,
    },
    {   /* [1472] */
        /* x, y, z */   706.2652f,             24.212442f, 2573.6902f,
    },
    {   /* [1473] */
        /* x, y, z */   728.6077f,              22.70719f, 2534.9297f,
    },
    {   /* [1474] */
        /* x, y, z */  724.17706f,              22.71477f, 2531.5283f,
    },
    {   /* [1475] */
        /* x, y, z */   717.3889f,              22.73004f, 2526.3032f,
    },
    {   /* [1476] */
        /* x, y, z */    745.531f,              22.68238f, 2547.9214f,
    },
    {   /* [1477] */
        /* x, y, z */   736.6426f,             22.694548f,  2541.098f,
    },
    {   /* [1478] */
        /* x, y, z */  734.10297f,             21.237606f, 2492.6826f,
    },
    {   /* [1479] */
        /* x, y, z */   741.1158f,             21.230633f, 2495.8977f,
    },
    {   /* [1480] */
        /* x, y, z */  746.24194f,             21.230667f, 2498.1938f,
    },
    {   /* [1481] */
        /* x, y, z */   750.9171f,             19.737307f,  2456.917f,
    },
    {   /* [1482] */
        /* x, y, z */   743.8345f,             19.735638f, 2455.7039f,
    },
    {   /* [1483] */
        /* x, y, z */   756.3955f,             19.742126f, 2457.8477f,
    },
    {   /* [1484] */
        /* x, y, z */  777.15625f,             19.761051f, 2461.1565f,
    },
    {   /* [1485] */
        /* x, y, z */   766.1607f,               19.7485f, 2459.2441f,
    },
    {   /* [1486] */
        /* x, y, z */   765.3987f,             21.233265f, 2506.7124f,
    },
    {   /* [1487] */
        /* x, y, z */   755.2555f,             21.227772f, 2502.0215f,
    },
    {   /* [1488] */
        /* x, y, z */   805.5569f,                   0.0f, 1317.3749f,
    },
    {   /* [1489] */
        /* x, y, z */   798.2511f,                   0.0f,  1314.569f,
    },
    {   /* [1490] */
        /* x, y, z */   792.9712f,                   0.0f, 1312.5413f,
    },
    {   /* [1491] */
        /* x, y, z */  818.50037f,                   0.0f,  1322.556f,
    },
    {   /* [1492] */
        /* x, y, z */   813.1134f,                   0.0f, 1320.3997f,
    },
    {   /* [1493] */
        /* x, y, z */  2084.9463f,                   0.0f, 3678.4424f,
    },
    {   /* [1494] */
        /* x, y, z */  2089.3386f,                   0.0f, 3685.0308f,
    },
    {   /* [1495] */
        /* x, y, z */  3953.9436f,                   0.0f, 2881.1865f,
    },
    {   /* [1496] */
        /* x, y, z */  3842.0586f,                   0.0f, 2814.6975f,
    },
    {   /* [1497] */
        /* x, y, z */  3892.9321f,                   0.0f, 2844.9297f,
    },
    {   /* [1498] */
        /* x, y, z */   3821.705f,                   0.0f, 2896.3147f,
    },
    {   /* [1499] */
        /* x, y, z */  3903.5786f,                   0.0f, 2851.2566f,
    },
    {   /* [1500] */
        /* x, y, z */   3828.831f,                   0.0f, 2905.8997f,
    },
    {   /* [1501] */
        /* x, y, z */  3942.7932f,                   0.0f, 2888.0632f,
    },
    {   /* [1502] */
        /* x, y, z */  3931.7158f,                   0.0f,  2894.895f,
    },
    {   /* [1503] */
        /* x, y, z */  2593.6162f,                  19.2f, 2842.8389f,
    },
    {   /* [1504] */
        /* x, y, z */   2511.462f,             25.800953f,  2716.987f,
    },
    {   /* [1505] */
        /* x, y, z */  2517.8633f,              25.84705f, 2712.9333f,
    },
    {   /* [1506] */
        /* x, y, z */  2576.3125f,             20.590328f, 2816.3313f,
    },
    {   /* [1507] */
        /* x, y, z */  2583.0496f,             20.437391f, 2812.1807f,
    },
    {   /* [1508] */
        /* x, y, z */  3835.4604f,                   0.0f,  2914.817f,
    },
    {   /* [1509] */
        /* x, y, z */  3903.4673f,                   0.0f, 2864.6848f,
    },
    {   /* [1510] */
        /* x, y, z */  3913.6025f,                   0.0f, 2857.2134f,
    },
    {   /* [1511] */
        /* x, y, z */    3934.98f,                   0.0f, 2841.4548f,
    },
    {   /* [1512] */
        /* x, y, z */  3893.4253f,                   0.0f, 2872.0874f,
    },
    {   /* [1513] */
        /* x, y, z */  3988.3157f,                   0.0f,  2856.069f,
    },
    {   /* [1514] */
        /* x, y, z */  3986.2954f,                   0.0f, 2851.4897f,
    },
    {   /* [1515] */
        /* x, y, z */  3984.1145f,                   0.0f, 2846.5464f,
    },
    {   /* [1516] */
        /* x, y, z */   2702.119f,                   0.0f,  4022.813f,
    },
    {   /* [1517] */
        /* x, y, z */  2555.4453f,                   0.0f, 4783.8403f,
    },
    {   /* [1518] */
        /* x, y, z */  2534.8938f,                   0.0f, 4780.8994f,
    },
    {   /* [1519] */
        /* x, y, z */  2514.1997f,                   0.0f, 4773.2983f,
    },
    {   /* [1520] */
        /* x, y, z */  2233.9653f,   1.8214406e-10f,   4389.95f,
    },
    {   /* [1521] */
        /* x, y, z */  2173.6536f,                   0.0f,   4342.22f,
    },
    {   /* [1522] */
        /* x, y, z */  2073.9631f,                   0.0f,  4188.635f,
    },
    {   /* [1523] */
        /* x, y, z */   2081.977f,                   0.0f,   3673.34f,
    },
    {   /* [1524] */
        /* x, y, z */   2085.787f,                   0.0f, 3679.7036f,
    },
    {   /* [1525] */
        /* x, y, z */  2793.9404f,    1.7958637e-9f, 3204.2856f,
    },
    {   /* [1526] */
        /* x, y, z */   2597.874f,             19.073917f,  2840.136f,
    },
    {   /* [1527] */
        /* x, y, z */   751.5766f,   1.3543143e-10f,  1863.679f,
    },
    {   /* [1528] */
        /* x, y, z */  757.21967f,                   0.0f, 1647.0317f,
    },
    {   /* [1529] */
        /* x, y, z */  795.75977f,                   0.0f, 1344.6456f,
    },
    {   /* [1530] */
        /* x, y, z */  1150.8726f,                   0.0f,  551.1255f,
    },
    {   /* [1531] */
        /* x, y, z */  1026.2377f,                   0.0f, 403.87637f,
    },
    {   /* [1532] */
        /* x, y, z */  747.07635f,   7.902823e-11f, 1883.6982f,
    },
    {   /* [1533] */
        /* x, y, z */   741.0788f,                   0.0f,  1932.072f,
    },
    {   /* [1534] */
        /* x, y, z */   747.1864f,                   0.0f,  1932.072f,
    },
    {   /* [1535] */
        /* x, y, z */  3935.7385f,                   0.0f,  2870.368f,
    },
};

int vertexIds0[] = { 1501, 1509, 1510, 1535, 1535, 1495 };
int vertexIds1[] = { 1535, 1387, 1386, 1388, 1389, 1495 };
int vertexIds2[] = { 1387, 1535, 1510, 1511 };
int vertexIds3[] = { 1533, 456, 44, 1534 };
int vertexIds4[] = { 1157, 1533, 1534, 1158 };
int vertexIds5[] = { 794, 798, 1532, 793 };
int vertexIds6[] = { 797, 452, 793, 1532, 799 };
int vertexIds7[] = { 795, 799, 1532, 798, 1527, 808 };
int vertexIds8[] = { 1270, 1348, 1531, 1277 };
int vertexIds9[] = { 874, 876, 1349, 1531, 1348 };
int vertexIds10[] = { 1277, 1531, 1349, 1350, 1271 };
int vertexIds11[] = { 1318, 30, 867, 1530, 1317 };
int vertexIds12[] = { 864, 1316, 1530, 867 };
int vertexIds13[] = { 863, 865, 1317, 1530, 1316 };
int vertexIds14[] = { 1488, 1529, 1219, 1221, 1222, 161, 1490, 1489 };
int vertexIds15[] = { 1488, 1492, 1223, 1327, 1529 };
int vertexIds16[] = { 1220, 1219, 1529, 1529, 1327, 841, 218 };
int vertexIds17[] = { 815, 1166, 1168, 1528, 819, 820 };
int vertexIds18[] = { 817, 821, 820, 819, 1528, 818, 816 };
int vertexIds19[] = { 1167, 818, 1528, 1168 };
int vertexIds20[] = { 806, 807, 1527, 798 };
int vertexIds21[] = { 809, 808, 1527, 807, 810 };
int vertexIds22[] = { 1506, 1507, 447, 1526, 1503 };
int vertexIds23[] = { 449, 1503, 1526 };
int vertexIds24[] = { 742, 449, 1526, 447, 743 };
int vertexIds25[] = { 1148, 1133, 1525, 1147 };
int vertexIds26[] = { 731, 1131, 1132, 1525, 1133, 732 };
int vertexIds27[] = { 1150, 1147, 1525, 1132, 50 };
int vertexIds28[] = { 1131, 48, 50, 1132 };
int vertexIds29[] = { 707, 1063, 1493, 1524, 1494 };
int vertexIds30[] = { 1064, 706, 1494, 1524 };
int vertexIds31[] = { 1523, 1493, 1063, 130 };
int vertexIds32[] = { 1064, 1524, 1493, 1523, 132 };
int vertexIds33[] = { 414, 1521, 1522, 1081 };
int vertexIds34[] = { 416, 1522, 1521 };
int vertexIds35[] = { 1028, 1035, 1520, 663 };
int vertexIds36[] = { 660, 663, 1520, 661, 658 };
int vertexIds37[] = { 664, 661, 1520, 1035, 1033 };
int vertexIds38[] = { 1518, 194, 247, 246, 245, 1519 };
int vertexIds39[] = { 192, 654, 652, 1519, 245 };
int vertexIds40[] = { 651, 1518, 1519, 652, 653 };
int vertexIds41[] = { 194, 1518, 1517, 243 };
int vertexIds42[] = { 648, 650, 1517, 1518, 651 };
int vertexIds43[] = { 454, 243, 1517, 650, 649 };
int vertexIds44[] = { 598, 607, 1516, 606, 602 };
int vertexIds45[] = { 601, 605, 606, 1516, 603 };
int vertexIds46[] = { 603, 1516, 607, 477 };
int vertexIds47[] = { 1389, 1388, 1513, 1513, 557, 86 };
int vertexIds48[] = { 1514, 1515, 84, 989 };
int vertexIds49[] = { 1513, 1514, 989, 557 };
int vertexIds50[] = { 1500, 1499, 1510, 1509, 1512, 1508 };
int vertexIds51[] = { 1511, 1510, 1499, 1497, 1496, 402 };
int vertexIds52[] = { 1507, 1506, 1504, 1505 };
int vertexIds53[] = { 1502, 403, 1508, 1512 };
int vertexIds54[] = { 1501, 1502, 1512, 1509 };
int vertexIds55[] = { 1498, 1497, 1499, 1500 };
int vertexIds56[] = { 1497, 1498, 405, 404, 1496 };
int vertexIds57[] = { 134, 131, 1078, 707, 1494, 1494, 706 };
int vertexIds58[] = { 1301, 1491, 1492, 1488, 1302 };
int vertexIds59[] = { 1491, 162, 1223, 1492 };
int vertexIds60[] = { 841, 1327, 1223, 162, 217 };
int vertexIds61[] = { 1488, 1489, 1303, 1302 };
int vertexIds62[] = { 1303, 1489, 1490, 1304 };
int vertexIds63[] = { 1486, 1487, 523, 524 };
int vertexIds64[] = { 348, 372, 1487, 1486 };
int vertexIds65[] = { 1484, 524, 523, 1485 };
int vertexIds66[] = { 347, 1484, 1485, 371 };
int vertexIds67[] = { 787, 525, 1482, 1481 };
int vertexIds68[] = { 1481, 1482, 383, 788 };
int vertexIds69[] = { 1483, 526, 787, 1481 };
int vertexIds70[] = { 359, 1483, 1481, 788 };
int vertexIds71[] = { 1479, 1478, 525, 787 };
int vertexIds72[] = { 786, 384, 1478, 1479 };
int vertexIds73[] = { 1480, 1479, 787, 526 };
int vertexIds74[] = { 360, 786, 1479, 1480 };
int vertexIds75[] = { 1473, 522, 785, 1474 };
int vertexIds76[] = { 360, 1473, 1474, 786 };
int vertexIds77[] = { 785, 521, 1475, 1474 };
int vertexIds78[] = { 1474, 1475, 384, 786 };
int vertexIds79[] = { 1476, 520, 519, 1477 };
int vertexIds80[] = { 348, 1476, 1477, 372 };
int vertexIds81[] = { 1468, 1469, 785, 522 };
int vertexIds82[] = { 361, 784, 1469, 1468 };
int vertexIds83[] = { 784, 385, 1470, 1469 };
int vertexIds84[] = { 1469, 1470, 521, 785 };
int vertexIds85[] = { 1471, 1472, 519, 520 };
int vertexIds86[] = { 349, 373, 1472, 1471 };
int vertexIds87[] = { 1463, 518, 783, 1464 };
int vertexIds88[] = { 361, 1463, 1464, 784 };
int vertexIds89[] = { 783, 517, 1465, 1464 };
int vertexIds90[] = { 1464, 1465, 385, 784 };
int vertexIds91[] = { 1466, 516, 515, 1467 };
int vertexIds92[] = { 349, 1466, 1467, 373 };
int vertexIds93[] = { 1458, 1459, 783, 518 };
int vertexIds94[] = { 362, 782, 1459, 1458 };
int vertexIds95[] = { 1459, 1460, 517, 783 };
int vertexIds96[] = { 782, 386, 1460, 1459 };
int vertexIds97[] = { 1461, 1462, 515, 516 };
int vertexIds98[] = { 350, 374, 1462, 1461 };
int vertexIds99[] = { 781, 514, 1453, 1454 };
int vertexIds100[] = { 1453, 386, 782, 1454 };
int vertexIds101[] = { 1455, 513, 781, 1454 };
int vertexIds102[] = { 362, 1455, 1454, 782 };
int vertexIds103[] = { 1456, 512, 511, 1457 };
int vertexIds104[] = { 350, 1456, 1457, 374 };
int vertexIds105[] = { 1449, 1448, 514, 781 };
int vertexIds106[] = { 780, 387, 1448, 1449 };
int vertexIds107[] = { 1450, 1449, 781, 513 };
int vertexIds108[] = { 363, 780, 1449, 1450 };
int vertexIds109[] = { 1451, 1452, 511, 512 };
int vertexIds110[] = { 351, 375, 1452, 1451 };
int vertexIds111[] = { 1443, 509, 779, 1444 };
int vertexIds112[] = { 363, 1443, 1444, 780 };
int vertexIds113[] = { 779, 510, 1445, 1444 };
int vertexIds114[] = { 1444, 1445, 387, 780 };
int vertexIds115[] = { 1446, 508, 507, 1447 };
int vertexIds116[] = { 351, 1446, 1447, 375 };
int vertexIds117[] = { 1438, 1439, 779, 509 };
int vertexIds118[] = { 364, 778, 1439, 1438 };
int vertexIds119[] = { 778, 388, 1440, 1439 };
int vertexIds120[] = { 1439, 1440, 510, 779 };
int vertexIds121[] = { 1441, 1442, 507, 508 };
int vertexIds122[] = { 352, 376, 1442, 1441 };
int vertexIds123[] = { 506, 777, 1434, 1433 };
int vertexIds124[] = { 1433, 1434, 778, 364 };
int vertexIds125[] = { 777, 505, 1435, 1434 };
int vertexIds126[] = { 1434, 1435, 388, 778 };
int vertexIds127[] = { 1436, 504, 503, 1437 };
int vertexIds128[] = { 352, 1436, 1437, 376 };
int vertexIds129[] = { 1431, 1432, 503, 504 };
int vertexIds130[] = { 353, 377, 1432, 1431 };
int vertexIds131[] = { 1429, 500, 499, 1430 };
int vertexIds132[] = { 353, 1429, 1430, 377 };
int vertexIds133[] = { 1427, 1428, 499, 500 };
int vertexIds134[] = { 354, 378, 1428, 1427 };
int vertexIds135[] = { 1424, 1425, 777, 506 };
int vertexIds136[] = { 365, 776, 1425, 1424 };
int vertexIds137[] = { 1425, 1426, 505, 777 };
int vertexIds138[] = { 776, 389, 1426, 1425 };
int vertexIds139[] = { 775, 501, 1421, 1422 };
int vertexIds140[] = { 1421, 389, 776, 1422 };
int vertexIds141[] = { 1423, 502, 775, 1422 };
int vertexIds142[] = { 365, 1423, 1422, 776 };
int vertexIds143[] = { 1418, 1419, 775, 502 };
int vertexIds144[] = { 366, 774, 1419, 1418 };
int vertexIds145[] = { 1419, 1420, 501, 775 };
int vertexIds146[] = { 774, 390, 1420, 1419 };
int vertexIds147[] = { 1414, 773, 497, 1413 };
int vertexIds148[] = { 774, 1414, 1413, 390 };
int vertexIds149[] = { 1415, 498, 773, 1414 };
int vertexIds150[] = { 366, 1415, 1414, 774 };
int vertexIds151[] = { 1416, 495, 496, 1417 };
int vertexIds152[] = { 354, 1416, 1417, 378 };
int vertexIds153[] = { 1408, 1409, 773, 498 };
int vertexIds154[] = { 367, 772, 1409, 1408 };
int vertexIds155[] = { 1409, 1410, 497, 773 };
int vertexIds156[] = { 772, 391, 1410, 1409 };
int vertexIds157[] = { 1411, 1412, 496, 495 };
int vertexIds158[] = { 355, 379, 1412, 1411 };
int vertexIds159[] = { 482, 178, 1138, 1369, 1405, 1405, 738 };
int vertexIds160[] = { 1406, 1405, 1369, 1370 };
int vertexIds161[] = { 739, 738, 1405, 1406 };
int vertexIds162[] = { 1407, 1406, 1370, 1371 };
int vertexIds163[] = { 739, 1406, 1407, 481 };
int vertexIds164[] = { 706, 1064, 1403, 1404 };
int vertexIds165[] = { 1403, 714, 1079, 1404 };
int vertexIds166[] = { 713, 709, 128, 1079, 714 };
int vertexIds167[] = { 1080, 1403, 1064, 132 };
int vertexIds168[] = { 1080, 126, 716, 714, 1403 };
int vertexIds169[] = { 1399, 1400, 700, 702, 212 };
int vertexIds170[] = { 1399, 208, 701, 1400 };
int vertexIds171[] = { 1400, 701, 686, 1401 };
int vertexIds172[] = { 1400, 1401, 680, 699, 700 };
int vertexIds173[] = { 1401, 686, 207, 1402 };
int vertexIds174[] = { 680, 1401, 1402, 211 };
int vertexIds175[] = { 1394, 206, 697, 1395 };
int vertexIds176[] = { 210, 1394, 1395, 696 };
int vertexIds177[] = { 1395, 697, 698, 695, 1396 };
int vertexIds178[] = { 1395, 1396, 693, 696 };
int vertexIds179[] = { 1397, 679, 205, 1398 };
int vertexIds180[] = { 678, 1397, 1398, 209 };
int vertexIds181[] = { 1396, 695, 679, 1397 };
int vertexIds182[] = { 693, 1396, 1397, 678 };
int vertexIds183[] = { 1029, 1393, 1391, 1390 };
int vertexIds184[] = { 1036, 1391, 1393, 669 };
int vertexIds185[] = { 669, 1393, 1392, 122, 670 };
int vertexIds186[] = { 1393, 1029, 1032, 1034, 1392 };
int vertexIds187[] = { 1392, 1034, 1031, 1334 };
int vertexIds188[] = { 1027, 1029, 1390, 1030, 1026 };
int vertexIds189[] = { 120, 119, 1335, 1391, 1391, 1036, 121 };
int vertexIds190[] = { 1335, 1030, 1390, 1391 };
int vertexIds191[] = { 1026, 665, 913, 666, 659, 662, 1027 };
int vertexIds192[] = { 1034, 1032, 1033, 1035 };
int vertexIds193[] = { 1028, 1031, 1034, 1035 };
int vertexIds194[] = { 1032, 1029, 1027, 1033 };
int vertexIds195[] = { 1386, 1387, 1515, 1514 };
int vertexIds196[] = { 1388, 1386, 1514, 1513 };
int vertexIds197[] = { 960, 472, 1385, 599, 598, 602, 600, 961 };
int vertexIds198[] = { 608, 607, 598, 599 };
int vertexIds199[] = { 476, 474, 1385, 472 };
int vertexIds200[] = { 476, 472, 1385, 474 };
int vertexIds201[] = { 1381, 1294, 1292, 1382 };
int vertexIds202[] = { 1292, 1293, 1383, 1382 };
int vertexIds203[] = { 31, 1381, 1382, 1383, 1384, 32 };
int vertexIds204[] = { 1293, 398, 1384, 1383 };
int vertexIds205[] = { 1379, 1380, 1376, 1264, 1268, 1263 };
int vertexIds206[] = { 1377, 1265, 1264, 1376 };
int vertexIds207[] = { 1378, 265, 1265, 1377 };
int vertexIds208[] = { 37, 1258, 1379, 413 };
int vertexIds209[] = { 160, 840, 1373, 1219, 1220 };
int vertexIds210[] = { 1216, 158, 840, 1211, 1212 };
int vertexIds211[] = { 158, 1375, 1374, 1373, 840 };
int vertexIds212[] = { 1221, 1374, 1375, 1222 };
int vertexIds213[] = { 1373, 1374, 1221, 1219 };
int vertexIds214[] = { 147, 1372, 1191, 824 };
int vertexIds215[] = { 1192, 151, 824, 1191 };
int vertexIds216[] = { 148, 1169, 1170, 1372, 147 };
int vertexIds217[] = { 234, 109, 901, 615, 1365, 632, 614 };
int vertexIds218[] = { 615, 110, 1368, 1366, 1367, 1365 };
int vertexIds219[] = { 897, 967, 110, 615 };
int vertexIds220[] = { 629, 630, 1367, 1366 };
int vertexIds221[] = { 631, 629, 1366, 1368 };
int vertexIds222[] = { 1367, 630, 632, 1365 };
int vertexIds223[] = { 829, 830, 1361, 831, 833, 1203, 1343 };
int vertexIds224[] = { 1180, 828, 830, 1194, 1193 };
int vertexIds225[] = { 828, 1362, 1363, 1364, 1361, 830 };
int vertexIds226[] = { 1199, 1200, 1363, 1362 };
int vertexIds227[] = { 1364, 1363, 1200, 835, 836 };
int vertexIds228[] = { 836, 831, 1361, 1364 };
int vertexIds229[] = { 87, 571, 1358, 572, 575, 1011, 1010 };
int vertexIds230[] = { 888, 89, 571, 1004, 1003 };
int vertexIds231[] = { 571, 89, 1360, 1359, 1358 };
int vertexIds232[] = { 1359, 1360, 427, 573, 574 };
int vertexIds233[] = { 572, 1358, 1359, 574 };
int vertexIds234[] = { 85, 562, 1357, 561, 559 };
int vertexIds235[] = { 556, 558, 562, 991, 992 };
int vertexIds236[] = { 562, 558, 1355, 1356, 1357 };
int vertexIds237[] = { 560, 569, 570, 1356, 1355 };
int vertexIds238[] = { 561, 1357, 1356, 570 };
int vertexIds239[] = { 395, 881, 882, 1351, 1351, 1282, 1285, 1287 };
int vertexIds240[] = { 1281, 1282, 1351, 1352 };
int vertexIds241[] = { 1351, 882, 883, 1352 };
int vertexIds242[] = { 1354, 884, 394, 1353 };
int vertexIds243[] = { 1283, 1281, 1354, 1353 };
int vertexIds244[] = { 1347, 872, 874, 1348, 1348, 1270 };
int vertexIds245[] = { 1349, 876, 873, 1350 };
int vertexIds246[] = { 1272, 1347, 1270, 1273 };
int vertexIds247[] = { 1277, 1276, 1273, 1270 };
int vertexIds248[] = { 1252, 1249, 1247, 1253 };
int vertexIds249[] = { 1346, 1247, 1249, 1251 };
int vertexIds250[] = { 29, 866, 1247, 1346 };
int vertexIds251[] = { 1345, 1234, 859, 1243, 1246, 858 };
int vertexIds252[] = { 1345, 267, 1228, 1233, 1313, 1234 };
int vertexIds253[] = { 1237, 859, 1234, 1236 };
int vertexIds254[] = { 1344, 1225, 850, 1230, 269 };
int vertexIds255[] = { 424, 849, 1310, 1225, 1344 };
int vertexIds256[] = { 1226, 1227, 850, 1225 };
int vertexIds257[] = { 1207, 1205, 1203, 1208 };
int vertexIds258[] = { 1343, 1203, 1205, 1206 };
int vertexIds259[] = { 1218, 1217, 159, 1201, 1213, 1341, 1341, 155 };
int vertexIds260[] = { 1341, 1342, 157, 156, 155 };
int vertexIds261[] = { 1212, 1342, 1341, 1213, 1216 };
int vertexIds262[] = { 157, 1342, 1204 };
int vertexIds263[] = { 1179, 1181, 1183, 1177 };
int vertexIds264[] = { 1340, 1177, 1183, 1184 };
int vertexIds265[] = { 147, 824, 825, 826, 1177, 1340 };
int vertexIds266[] = { 1173, 1175, 1165, 1167 };
int vertexIds267[] = { 1339, 1165, 1175, 1176 };
int vertexIds268[] = { 43, 817, 816, 1165, 1339 };
int vertexIds269[] = { 1192, 1171, 1175, 1173, 1172 };
int vertexIds270[] = { 149, 152, 1171, 1170, 1169, 150 };
int vertexIds271[] = { 1171, 152, 1176, 1175 };
int vertexIds272[] = { 1338, 1115, 1113, 1123, 186 };
int vertexIds273[] = { 54, 725, 1127, 1115, 1338 };
int vertexIds274[] = { 1116, 1113, 1115, 1117 };
int vertexIds275[] = { 1337, 1102, 1094, 1107, 722 };
int vertexIds276[] = { 1337, 140, 1095, 1093, 1109, 1102 };
int vertexIds277[] = { 1099, 1094, 1102, 1100 };
int vertexIds278[] = { 1336, 1074, 1069, 1076, 1071 };
int vertexIds279[] = { 1336, 684, 687, 1074 };
int vertexIds280[] = { 1073, 1068, 1069, 1074 };
int vertexIds281[] = { 414, 1082, 122, 1392, 1334 };
int vertexIds282[] = { 175, 1333, 236, 235 };
int vertexIds283[] = { 955, 612, 113, 1333 };
int vertexIds284[] = { 175, 613, 616, 618, 955, 1333 };
int vertexIds285[] = { 623, 954, 955, 618 };
int vertexIds286[] = { 1329, 591, 465, 1328 };
int vertexIds287[] = { 1328, 103, 894, 590, 589, 588, 1329 };
int vertexIds288[] = { 1330, 895, 591, 1329 };
int vertexIds289[] = { 467, 972, 1331, 1332 };
int vertexIds290[] = { 972, 895, 1330, 1331 };
int vertexIds291[] = { 1325, 1309, 1308, 1326 };
int vertexIds292[] = { 263, 264, 1325, 1326 };
int vertexIds293[] = { 1324, 270, 272, 1323 };
int vertexIds294[] = { 275, 274, 1324, 1323 };
int vertexIds295[] = { 1321, 1319, 1320, 1322 };
int vertexIds296[] = { 1319, 422, 1300, 1320 };
int vertexIds297[] = { 29, 861, 1244, 1242, 863, 1316, 1316, 864, 866 };
int vertexIds298[] = { 1314, 1315, 1235, 1236 };
int vertexIds299[] = { 860, 271, 1315, 1314 };
int vertexIds300[] = { 1313, 1233, 860, 1314 };
int vertexIds301[] = { 1234, 1313, 1314, 1236 };
int vertexIds302[] = { 1311, 1224, 1226, 1312 };
int vertexIds303[] = { 423, 1311, 1312, 856 };
int vertexIds304[] = { 1312, 1310, 849, 856 };
int vertexIds305[] = { 1226, 1225, 1310, 1312 };
int vertexIds306[] = { 418, 28, 853, 852 };
int vertexIds307[] = { 854, 847, 846, 853 };
int vertexIds308[] = { 853, 846, 845, 852 };
int vertexIds309[] = { 1306, 1307, 259, 260 };
int vertexIds310[] = { 171, 173, 1307, 1306 };
int vertexIds311[] = { 1275, 1305, 170, 886, 878 };
int vertexIds312[] = { 1305, 173, 171, 170 };
int vertexIds313[] = { 1275, 1276, 1274, 1305 };
int vertexIds314[] = { 173, 1305, 1274 };
int vertexIds315[] = { 1276, 1277, 1271, 1274 };
int vertexIds316[] = { 167, 887, 886, 170 };
int vertexIds317[] = { 1301, 1302, 1298, 1297 };
int vertexIds318[] = { 1302, 1303, 1299, 1298 };
int vertexIds319[] = { 1299, 1303, 1304, 430, 431, 1300 };
int vertexIds320[] = { 1297, 1298, 842, 421 };
int vertexIds321[] = { 1298, 1299, 843, 842 };
int vertexIds322[] = { 843, 1299, 1300, 422 };
int vertexIds323[] = { 1294, 1290, 1288, 1292 };
int vertexIds324[] = { 1290, 1287, 1285, 1288 };
int vertexIds325[] = { 1295, 397, 396, 1296 };
int vertexIds326[] = { 1296, 34, 33, 1295 };
int vertexIds327[] = { 1291, 396, 397, 398 };
int vertexIds328[] = { 398, 1293, 1292, 1288, 1289 };
int vertexIds329[] = { 1289, 1288, 1285, 1284, 1286 };
int vertexIds330[] = { 1286, 396, 1291 };
int vertexIds331[] = { 1284, 1285, 1282, 1281 };
int vertexIds332[] = { 1286, 1284, 1281, 1283 };
int vertexIds333[] = { 1279, 1280, 1278, 169, 168, 172 };
int vertexIds334[] = { 1279, 1275, 878, 1280 };
int vertexIds335[] = { 879, 165, 169, 1278, 1280, 1280, 878 };
int vertexIds336[] = { 1279, 1273, 1276, 1275 };
int vertexIds337[] = { 172, 1272, 1273, 1279 };
int vertexIds338[] = { 872, 870, 1269, 1269, 875, 874 };
int vertexIds339[] = { 875, 877, 876, 874 };
int vertexIds340[] = { 1267, 868, 1263, 1268 };
int vertexIds341[] = { 1266, 1267, 1268, 1264 };
int vertexIds342[] = { 1269, 1267, 1266, 875 };
int vertexIds343[] = { 870, 868, 1267, 1269 };
int vertexIds344[] = { 871, 877, 875, 1266, 869 };
int vertexIds345[] = { 871, 869, 264, 263 };
int vertexIds346[] = { 265, 264, 869 };
int vertexIds347[] = { 869, 1266, 1264, 1265, 265 };
int vertexIds348[] = { 1249, 1252, 1259, 1260 };
int vertexIds349[] = { 1251, 1249, 1260, 1261 };
int vertexIds350[] = { 1256, 1259, 1262, 1378, 1377, 1376 };
int vertexIds351[] = { 1259, 1252, 1250, 1262 };
int vertexIds352[] = { 1258, 1254, 1257, 1255, 1380, 1379 };
int vertexIds353[] = { 1259, 1256, 1255, 1257, 1260 };
int vertexIds354[] = { 1260, 1257, 1254, 1261 };
int vertexIds355[] = { 1255, 1256, 1376, 1380 };
int vertexIds356[] = { 1248, 1250, 1252, 1253 };
int vertexIds357[] = { 1247, 866, 864, 867, 1253 };
int vertexIds358[] = { 1245, 1244, 861, 436, 437 };
int vertexIds359[] = { 1242, 1244, 1245, 1241 };
int vertexIds360[] = { 1245, 1246, 1243, 1241 };
int vertexIds361[] = { 858, 1246, 1245, 437 };
int vertexIds362[] = { 1238, 862, 865, 863, 1242, 1241 };
int vertexIds363[] = { 1241, 1243, 859, 1237, 857, 1238 };
int vertexIds364[] = { 1238, 857, 439, 1239 };
int vertexIds365[] = { 862, 1238, 1239 };
int vertexIds366[] = { 862, 1239, 1240, 1239, 440, 441, 442 };
int vertexIds367[] = { 1236, 1235, 857, 1237 };
int vertexIds368[] = { 1232, 1231, 271, 860, 1233 };
int vertexIds369[] = { 1228, 1229, 1232, 1233 };
int vertexIds370[] = { 1232, 850, 1227, 273, 1231 };
int vertexIds371[] = { 1229, 1230, 850, 1232 };
int vertexIds372[] = { 1231, 272, 270, 271 };
int vertexIds373[] = { 1231, 273, 272 };
int vertexIds374[] = { 1226, 1224, 273, 1227 };
int vertexIds375[] = { 1229, 1228, 267, 266, 268 };
int vertexIds376[] = { 1229, 268, 269, 1230 };
int vertexIds377[] = { 1217, 1218, 262, 261, 1321, 1322 };
int vertexIds378[] = { 158, 1216, 1213, 1201, 159 };
int vertexIds379[] = { 1212, 1214, 1209, 1215, 1204, 1342 };
int vertexIds380[] = { 1210, 1202, 1204, 1215, 1215, 1209 };
int vertexIds381[] = { 1212, 1211, 1205, 1207, 1214 };
int vertexIds382[] = { 1209, 1214, 1214, 1207, 1208, 1210 };
int vertexIds383[] = { 1211, 840, 160 };
int vertexIds384[] = { 1205, 1211, 160, 1206 };
int vertexIds385[] = { 491, 492, 156, 157, 157 };
int vertexIds386[] = { 834, 1202, 1210, 837 };
int vertexIds387[] = { 1203, 833, 839, 1208 };
int vertexIds388[] = { 1210, 1208, 839, 837 };
int vertexIds389[] = { 1200, 1199, 832, 838, 835 };
int vertexIds390[] = { 1195, 1186, 1198, 1197, 1196 };
int vertexIds391[] = { 1196, 1197, 1182 };
int vertexIds392[] = { 1197, 1198, 1180, 1193 };
int vertexIds393[] = { 1182, 1197, 1193, 1181 };
int vertexIds394[] = { 828, 1180, 1198, 1186, 1185 };
int vertexIds395[] = { 154, 153, 1195, 1196 };
int vertexIds396[] = { 1193, 1194, 1183, 1181 };
int vertexIds397[] = { 1194, 829, 1184, 1183 };
int vertexIds398[] = { 830, 829, 1194 };
int vertexIds399[] = { 1178, 1179, 827, 410 };
int vertexIds400[] = { 827, 1179, 1177, 826 };
int vertexIds401[] = { 825, 411, 410, 827, 826 };
int vertexIds402[] = { 151, 1192, 1172, 1174 };
int vertexIds403[] = { 142, 143, 1190, 1189 };
int vertexIds404[] = { 1190, 222, 221, 1189 };
int vertexIds405[] = { 1187, 1188, 494, 493 };
int vertexIds406[] = { 1186, 1188, 1187, 1185 };
int vertexIds407[] = { 1181, 1179, 1178, 1182 };
int vertexIds408[] = { 1172, 1173, 1167, 1168 };
int vertexIds409[] = { 1166, 1174, 1172, 1168 };
int vertexIds410[] = { 1192, 1191, 1372, 1170, 1171 };
int vertexIds411[] = { 214, 213, 150, 1169, 1169, 148 };
int vertexIds412[] = { 40, 152, 149, 41 };
int vertexIds413[] = { 1163, 813, 1160, 1162 };
int vertexIds414[] = { 1161, 804, 1163, 1162 };
int vertexIds415[] = { 144, 1159, 1161, 1162 };
int vertexIds416[] = { 1162, 1160, 812, 144 };
int vertexIds417[] = { 1164, 811, 823, 813, 1163 };
int vertexIds418[] = { 1163, 804, 810, 807, 1164 };
int vertexIds419[] = { 1164, 807, 806, 805, 143 };
int vertexIds420[] = { 1164, 143, 142, 811 };
int vertexIds421[] = { 455, 803, 802, 801, 800, 804, 1161, 1159 };
int vertexIds422[] = { 145, 812, 1160, 813, 814 };
int vertexIds423[] = { 823, 822, 814, 813 };
int vertexIds424[] = { 800, 809, 810, 804 };
int vertexIds425[] = { 490, 1156, 1155, 450 };
int vertexIds426[] = { 455, 1155, 1156, 45 };
int vertexIds427[] = { 489, 451, 1157, 1158 };
int vertexIds428[] = { 56, 1154, 1153, 57 };
int vertexIds429[] = { 141, 136, 1153, 1154 };
int vertexIds430[] = { 549, 1151, 1152, 548 };
int vertexIds431[] = { 547, 1152, 1151, 546 };
int vertexIds432[] = { 1148, 1147, 1144, 1140 };
int vertexIds433[] = { 51, 732, 1149, 1149, 1145, 1139, 176 };
int vertexIds434[] = { 1149, 732, 1133, 1148 };
int vertexIds435[] = { 1145, 1149, 1148, 1140 };
int vertexIds436[] = { 1144, 1147, 1150, 1143 };
int vertexIds437[] = { 1142, 1140, 1144, 1143, 1146 };
int vertexIds438[] = { 1134, 1142, 1146, 1371, 1370, 1369 };
int vertexIds439[] = { 1142, 1141, 1139, 1145, 1140 };
int vertexIds440[] = { 1135, 180, 181, 177, 1141, 1136 };
int vertexIds441[] = { 177, 176, 1139, 1141 };
int vertexIds442[] = { 1145, 1140, 1145, 1139 };
int vertexIds443[] = { 1136, 1141, 1142, 1134, 1137 };
int vertexIds444[] = { 47, 46, 177, 181 };
int vertexIds445[] = { 1135, 1136, 1137, 1138, 178, 179 };
int vertexIds446[] = { 1134, 1369, 1138, 1137 };
int vertexIds447[] = { 443, 180, 1135, 1135, 179, 444 };
int vertexIds448[] = { 48, 1131, 1130, 728 };
int vertexIds449[] = { 731, 730, 1130, 1131 };
int vertexIds450[] = { 1121, 1120, 728, 1130, 1130, 730 };
int vertexIds451[] = { 1117, 1128, 1129, 1114 };
int vertexIds452[] = { 1127, 725, 727, 1128 };
int vertexIds453[] = { 1128, 727, 55, 1129 };
int vertexIds454[] = { 1115, 1127, 1128, 1117 };
int vertexIds455[] = { 1126, 1125, 1119, 1118 };
int vertexIds456[] = { 182, 1125, 1126, 183 };
int vertexIds457[] = { 1122, 185, 186, 1123 };
int vertexIds458[] = { 1121, 1122, 1123, 1113 };
int vertexIds459[] = { 1122, 1124, 729, 184, 185 };
int vertexIds460[] = { 1124, 1122, 1121, 730 };
int vertexIds461[] = { 49, 729, 1124, 1124, 730, 731 };
int vertexIds462[] = { 1120, 1121, 1113, 1116, 1112 };
int vertexIds463[] = { 1120, 1118, 1119, 728 };
int vertexIds464[] = { 1112, 1116, 1117, 1114 };
int vertexIds465[] = { 1111, 1110, 1098, 720 };
int vertexIds466[] = { 1100, 1110, 1111, 1101 };
int vertexIds467[] = { 1110, 1109, 1093, 1098 };
int vertexIds468[] = { 1102, 1109, 1110, 1100 };
int vertexIds469[] = { 1108, 724, 1106, 1105 };
int vertexIds470[] = { 1104, 550, 726, 724, 1108 };
int vertexIds471[] = { 1104, 1108, 1094, 1099, 721 };
int vertexIds472[] = { 1094, 1108, 1105, 1107 };
int vertexIds473[] = { 1105, 1106, 723, 1103 };
int vertexIds474[] = { 1107, 1105, 1103, 722 };
int vertexIds475[] = { 725, 54, 723, 1106, 1106, 724 };
int vertexIds476[] = { 1104, 549, 548, 550 };
int vertexIds477[] = { 721, 549, 1104 };
int vertexIds478[] = { 721, 1099, 1100, 1101 };
int vertexIds479[] = { 1097, 1092, 720, 1098, 1098, 1093 };
int vertexIds480[] = { 1096, 1095, 140, 139, 137 };
int vertexIds481[] = { 1096, 1097, 1093, 1095 };
int vertexIds482[] = { 1092, 1097, 1089, 1091, 1083 };
int vertexIds483[] = { 1089, 1097, 1096, 1087 };
int vertexIds484[] = { 1096, 137, 138, 1087 };
int vertexIds485[] = { 1092, 136, 141, 720 };
int vertexIds486[] = { 1091, 1090, 1084, 1083 };
int vertexIds487[] = { 1089, 1088, 1090, 1091 };
int vertexIds488[] = { 1087, 1086, 1088, 1089 };
int vertexIds489[] = { 1085, 1086, 1087, 138 };
int vertexIds490[] = { 414, 1081, 415, 1082 };
int vertexIds491[] = { 126, 1080, 133, 125 };
int vertexIds492[] = { 132, 133, 1080 };
int vertexIds493[] = { 1404, 1079, 128, 127, 135 };
int vertexIds494[] = { 135, 134, 706, 1404 };
int vertexIds495[] = { 1065, 1077, 1076, 1069 };
int vertexIds496[] = { 1077, 124, 1071, 1076 };
int vertexIds497[] = { 1078, 1077, 1065, 707 };
int vertexIds498[] = { 124, 1077, 1078, 131 };
int vertexIds499[] = { 1068, 1073, 1072, 1067 };
int vertexIds500[] = { 1072, 1075, 1070, 1067 };
int vertexIds501[] = { 1065, 1069, 1068, 1067, 1070, 1066 };
int vertexIds502[] = { 1065, 1066, 130, 1063, 707 };
int vertexIds503[] = { 130, 1066, 123, 129 };
int vertexIds504[] = { 1070, 123, 1066 };
int vertexIds505[] = { 1061, 407, 1051, 1060 };
int vertexIds506[] = { 674, 1061, 1060, 689 };
int vertexIds507[] = { 1061, 1062, 672, 407 };
int vertexIds508[] = { 674, 676, 1062, 1061 };
int vertexIds509[] = { 677, 203, 672, 1062, 1062, 676 };
int vertexIds510[] = { 1051, 408, 1045, 675, 1057, 689, 1060, 1060 };
int vertexIds511[] = { 673, 671, 692, 676, 674 };
int vertexIds512[] = { 1057, 1058, 690, 689 };
int vertexIds513[] = { 691, 1058, 1057, 675 };
int vertexIds514[] = { 1058, 1059, 688, 690 };
int vertexIds515[] = { 409, 1059, 1058, 691 };
int vertexIds516[] = { 1040, 121, 1036, 669, 1054, 1054, 1041 };
int vertexIds517[] = { 1054, 1055, 1043, 1041 };
int vertexIds518[] = { 670, 1055, 1054, 669 };
int vertexIds519[] = { 1056, 1055, 670, 122 };
int vertexIds520[] = { 1043, 1055, 1056, 1042 };
int vertexIds521[] = { 258, 257, 1053, 1052 };
int vertexIds522[] = { 1052, 1053, 256, 255 };
int vertexIds523[] = { 673, 674, 689, 690, 688 };
int vertexIds524[] = { 1048, 1038, 1044, 1039, 1047 };
int vertexIds525[] = { 1048, 1047, 409, 691, 675 };
int vertexIds526[] = { 1049, 1048, 675, 1045 };
int vertexIds527[] = { 1046, 1038, 1048, 1049 };
int vertexIds528[] = { 1050, 1037, 1046, 1049 };
int vertexIds529[] = { 408, 1050, 1049, 1045 };
int vertexIds530[] = { 406, 530, 529, 1037, 1050, 1050 };
int vertexIds531[] = { 1041, 1038, 1046, 1037, 1040 };
int vertexIds532[] = { 1044, 1038, 1041, 1043 };
int vertexIds533[] = { 1042, 1039, 1044, 1043 };
int vertexIds534[] = { 644, 1023, 1023, 929, 930, 921, 188 };
int vertexIds535[] = { 1024, 1023, 644, 657 };
int vertexIds536[] = { 929, 1023, 1024, 928 };
int vertexIds537[] = { 928, 1024, 1025, 927 };
int vertexIds538[] = { 1025, 1024, 657, 187 };
int vertexIds539[] = { 1020, 634, 116, 1021 };
int vertexIds540[] = { 947, 1020, 1021, 945 };
int vertexIds541[] = { 1022, 633, 634, 1020 };
int vertexIds542[] = { 944, 1022, 1020, 947 };
int vertexIds543[] = { 114, 633, 1022, 1022, 944, 943 };
int vertexIds544[] = { 1018, 1013, 1012, 1014, 1017 };
int vertexIds545[] = { 96, 579, 1018, 1017 };
int vertexIds546[] = { 1017, 94, 95, 96 };
int vertexIds547[] = { 1014, 94, 1017 };
int vertexIds548[] = { 1019, 1015, 1013, 1018 };
int vertexIds549[] = { 579, 892, 1019, 1018 };
int vertexIds550[] = { 93, 1016, 1015, 1019 };
int vertexIds551[] = { 1019, 892, 98, 97, 93 };
int vertexIds552[] = { 1013, 1008, 1007, 1012 };
int vertexIds553[] = { 1012, 1007, 1009, 1014 };
int vertexIds554[] = { 1010, 1011, 1015, 1016 };
int vertexIds555[] = { 1011, 1008, 1013, 1015 };
int vertexIds556[] = { 87, 1010, 226, 225 };
int vertexIds557[] = { 78, 79, 1005, 1006 };
int vertexIds558[] = { 95, 94, 1006, 1005 };
int vertexIds559[] = { 1002, 1003, 993, 994, 995 };
int vertexIds560[] = { 1003, 1002, 889, 888 };
int vertexIds561[] = { 1003, 1004, 996, 993 };
int vertexIds562[] = { 1002, 92, 91, 90, 889 };
int vertexIds563[] = { 995, 92, 1002 };
int vertexIds564[] = { 1004, 87, 997, 996 };
int vertexIds565[] = { 571, 87, 1004 };
int vertexIds566[] = { 993, 998, 999, 994 };
int vertexIds567[] = { 999, 1000, 995, 994 };
int vertexIds568[] = { 996, 1001, 998, 993 };
int vertexIds569[] = { 563, 565, 1001, 996, 997 };
int vertexIds570[] = { 991, 990, 988, 992 };
int vertexIds571[] = { 556, 992, 553, 554 };
int vertexIds572[] = { 552, 555, 554, 553 };
int vertexIds573[] = { 989, 988, 990, 557 };
int vertexIds574[] = { 988, 986, 553, 992 };
int vertexIds575[] = { 986, 988, 989, 84 };
int vertexIds576[] = { 990, 987, 86, 557 };
int vertexIds577[] = { 85, 987, 990, 991 };
int vertexIds578[] = { 984, 101, 595, 893, 983 };
int vertexIds579[] = { 983, 975, 981, 974, 984 };
int vertexIds580[] = { 104, 976, 973, 985 };
int vertexIds581[] = { 985, 894, 103, 102, 104 };
int vertexIds582[] = { 983, 893, 894, 985 };
int vertexIds583[] = { 973, 975, 983, 985 };
int vertexIds584[] = { 984, 99, 100, 101 };
int vertexIds585[] = { 974, 99, 984 };
int vertexIds586[] = { 981, 982, 978, 974 };
int vertexIds587[] = { 975, 979, 982, 981 };
int vertexIds588[] = { 980, 98, 892, 579, 580, 582, 977 };
int vertexIds589[] = { 980, 977, 973, 976 };
int vertexIds590[] = { 977, 979, 975, 973 };
int vertexIds591[] = { 98, 980, 232, 231 };
int vertexIds592[] = { 971, 969, 895, 972, 972, 467 };
int vertexIds593[] = { 896, 968, 969, 596 };
int vertexIds594[] = { 969, 968, 591, 895 };
int vertexIds595[] = { 968, 970, 478, 465, 591 };
int vertexIds596[] = { 968, 896, 464, 466, 970 };
int vertexIds597[] = { 969, 971, 468, 610, 611, 596 };
int vertexIds598[] = { 463, 478, 970, 970, 466, 462 };
int vertexIds599[] = { 899, 966, 967, 897, 900 };
int vertexIds600[] = { 966, 957, 965, 959, 967 };
int vertexIds601[] = { 105, 956, 957, 966 };
int vertexIds602[] = { 105, 966, 899, 898, 107, 106 };
int vertexIds603[] = { 967, 959, 958, 110 };
int vertexIds604[] = { 964, 965, 957, 961 };
int vertexIds605[] = { 963, 959, 965, 964 };
int vertexIds606[] = { 604, 605, 963, 964 };
int vertexIds607[] = { 961, 957, 956, 960 };
int vertexIds608[] = { 958, 959, 963, 962 };
int vertexIds609[] = { 951, 952, 953, 111 };
int vertexIds610[] = { 903, 954, 952, 951 };
int vertexIds611[] = { 955, 954, 903, 612 };
int vertexIds612[] = { 950, 948, 903, 951, 951, 111 };
int vertexIds613[] = { 948, 949, 612, 903 };
int vertexIds614[] = { 904, 116, 634, 633, 949, 948 };
int vertexIds615[] = { 612, 949, 114, 113 };
int vertexIds616[] = { 633, 114, 949 };
int vertexIds617[] = { 950, 117, 902, 904, 948 };
int vertexIds618[] = { 950, 112, 118, 117 };
int vertexIds619[] = { 111, 112, 950 };
int vertexIds620[] = { 938, 946, 947, 945 };
int vertexIds621[] = { 946, 937, 944, 947 };
int vertexIds622[] = { 940, 941, 937, 946, 938 };
int vertexIds623[] = { 944, 937, 939, 936, 943 };
int vertexIds624[] = { 940, 202, 910, 635, 941 };
int vertexIds625[] = { 942, 197, 936, 939 };
int vertexIds626[] = { 942, 907, 199, 198, 197 };
int vertexIds627[] = { 941, 635, 907, 942 };
int vertexIds628[] = { 937, 941, 942, 939 };
int vertexIds629[] = { 202, 940, 200, 201 };
int vertexIds630[] = { 938, 200, 940 };
int vertexIds631[] = { 929, 933, 935, 935, 934, 930 };
int vertexIds632[] = { 931, 932, 928, 927 };
int vertexIds633[] = { 928, 932, 933, 929 };
int vertexIds634[] = { 926, 933, 932, 931, 924 };
int vertexIds635[] = { 925, 919, 934, 935 };
int vertexIds636[] = { 668, 924, 251, 250 };
int vertexIds637[] = { 931, 251, 924 };
int vertexIds638[] = { 913, 665, 252, 919, 925 };
int vertexIds639[] = { 925, 926, 666, 913 };
int vertexIds640[] = { 935, 933, 926, 925 };
int vertexIds641[] = { 926, 924, 668, 667, 666 };
int vertexIds642[] = { 917, 250, 251, 918 };
int vertexIds643[] = { 921, 922, 237, 188 };
int vertexIds644[] = { 922, 923, 916, 237 };
int vertexIds645[] = { 62, 920, 919, 252 };
int vertexIds646[] = { 918, 253, 254, 917 };
int vertexIds647[] = { 914, 235, 236, 915 };
int vertexIds648[] = { 247, 911, 912, 246 };
int vertexIds649[] = { 911, 248, 249, 912 };
int vertexIds650[] = { 241, 645, 646, 195 };
int vertexIds651[] = { 910, 646, 636, 635 };
int vertexIds652[] = { 195, 646, 910, 202 };
int vertexIds653[] = { 908, 909, 64, 63 };
int vertexIds654[] = { 909, 908, 201, 200 };
int vertexIds655[] = { 636, 196, 199, 907, 907, 635 };
int vertexIds656[] = { 597, 474, 476, 464, 896, 596 };
int vertexIds657[] = { 475, 471, 470, 474, 597 };
int vertexIds658[] = { 905, 906, 115, 902, 117 };
int vertexIds659[] = { 905, 68, 67, 906 };
int vertexIds660[] = { 904, 902, 115, 116 };
int vertexIds661[] = { 898, 899, 900, 901, 109, 108 };
int vertexIds662[] = { 901, 900, 897, 615 };
int vertexIds663[] = { 71, 107, 898, 108, 72 };
int vertexIds664[] = { 90, 890, 891, 88 };
int vertexIds665[] = { 445, 446, 891, 890 };
int vertexIds666[] = { 89, 888, 889, 90, 88 };
int vertexIds667[] = { 85, 991, 562 };
int vertexIds668[] = { 885, 884, 883, 882, 880 };
int vertexIds669[] = { 885, 164, 394, 884 };
int vertexIds670[] = { 887, 879, 878, 886 };
int vertexIds671[] = { 880, 879, 887, 885 };
int vertexIds672[] = { 164, 885, 887, 167 };
int vertexIds673[] = { 163, 880, 881, 395 };
int vertexIds674[] = { 165, 879, 880, 163 };
int vertexIds675[] = { 877, 871, 873, 876 };
int vertexIds676[] = { 1248, 1253, 867, 30 };
int vertexIds677[] = { 865, 862, 438, 1318, 1317 };
int vertexIds678[] = { 422, 401, 851, 843 };
int vertexIds679[] = { 844, 851, 852, 845 };
int vertexIds680[] = { 401, 418, 852, 851 };
int vertexIds681[] = { 425, 855, 854, 419 };
int vertexIds682[] = { 419, 854, 853, 28 };
int vertexIds683[] = { 425, 423, 856, 855 };
int vertexIds684[] = { 855, 856, 849, 848 };
int vertexIds685[] = { 854, 855, 848, 847 };
int vertexIds686[] = { 851, 844, 842, 843 };
int vertexIds687[] = { 417, 400, 844, 845 };
int vertexIds688[] = { 846, 847, 420, 27 };
int vertexIds689[] = { 848, 849, 424, 426 };
int vertexIds690[] = { 847, 848, 426, 420 };
int vertexIds691[] = { 417, 845, 846, 27 };
int vertexIds692[] = { 842, 844, 400, 421 };
int vertexIds693[] = { 215, 216, 218, 841, 217 };
int vertexIds694[] = { 839, 836, 835, 838, 837 };
int vertexIds695[] = { 839, 833, 831, 836 };
int vertexIds696[] = { 832, 834, 837, 838 };
int vertexIds697[] = { 824, 151, 411, 825 };
int vertexIds698[] = { 146, 42, 821, 822 };
int vertexIds699[] = { 811, 146, 822, 823 };
int vertexIds700[] = { 42, 815, 820, 821 };
int vertexIds701[] = { 817, 814, 822, 821 };
int vertexIds702[] = { 1167, 1165, 816, 818 };
int vertexIds703[] = { 145, 814, 817, 43 };
int vertexIds704[] = { 801, 795, 808, 809, 809, 800 };
int vertexIds705[] = { 801, 802, 796, 795, 795 };
int vertexIds706[] = { 805, 806, 798, 794 };
int vertexIds707[] = { 796, 797, 799, 795 };
int vertexIds708[] = { 456, 452, 797, 796, 802, 803, 791 };
int vertexIds709[] = { 461, 44, 791, 792 };
int vertexIds710[] = { 792, 791, 803, 459 };
int vertexIds711[] = { 788, 383, 382, 789 };
int vertexIds712[] = { 358, 359, 788, 789 };
int vertexIds713[] = { 790, 789, 382, 461 };
int vertexIds714[] = { 358, 789, 790, 459 };
int vertexIds715[] = { 771, 392, 391, 772 };
int vertexIds716[] = { 368, 771, 772, 367 };
int vertexIds717[] = { 393, 392, 771, 770 };
int vertexIds718[] = { 368, 369, 770, 771 };
int vertexIds719[] = { 393, 770, 769, 4 };
int vertexIds720[] = { 369, 5, 769, 770 };
int vertexIds721[] = { 8, 768, 769, 5 };
int vertexIds722[] = { 342, 0, 763, 762 };
int vertexIds723[] = { 1, 344, 762, 763 };
int vertexIds724[] = { 23, 764, 763, 0 };
int vertexIds725[] = { 763, 764, 24, 1 };
int vertexIds726[] = { 765, 764, 23, 19 };
int vertexIds727[] = { 24, 764, 765, 20 };
int vertexIds728[] = { 766, 765, 19, 15 };
int vertexIds729[] = { 20, 765, 766, 16 };
int vertexIds730[] = { 11, 767, 766, 15 };
int vertexIds731[] = { 766, 767, 12, 16 };
int vertexIds732[] = { 7, 768, 767, 11 };
int vertexIds733[] = { 767, 768, 8, 12 };
int vertexIds734[] = { 769, 768, 7, 4 };
int vertexIds735[] = { 340, 761, 762, 344 };
int vertexIds736[] = { 342, 762, 761, 338 };
int vertexIds737[] = { 334, 338, 761, 760 };
int vertexIds738[] = { 334, 760, 759, 330 };
int vertexIds739[] = { 761, 340, 336, 760 };
int vertexIds740[] = { 326, 330, 759, 758 };
int vertexIds741[] = { 758, 759, 332, 328 };
int vertexIds742[] = { 759, 760, 336, 332 };
int vertexIds743[] = { 322, 326, 758, 757 };
int vertexIds744[] = { 757, 758, 328, 324 };
int vertexIds745[] = { 322, 757, 756, 318 };
int vertexIds746[] = { 756, 757, 324, 321 };
int vertexIds747[] = { 755, 756, 321, 487 };
int vertexIds748[] = { 316, 754, 755, 487 };
int vertexIds749[] = { 488, 318, 756, 755 };
int vertexIds750[] = { 316, 312, 753, 754 };
int vertexIds751[] = { 754, 314, 488, 755 };
int vertexIds752[] = { 312, 308, 752, 753 };
int vertexIds753[] = { 754, 753, 310, 314 };
int vertexIds754[] = { 304, 751, 752, 308 };
int vertexIds755[] = { 753, 752, 306, 310 };
int vertexIds756[] = { 300, 750, 751, 304 };
int vertexIds757[] = { 752, 751, 302, 306 };
int vertexIds758[] = { 296, 749, 750, 300 };
int vertexIds759[] = { 751, 750, 298, 302 };
int vertexIds760[] = { 292, 748, 749, 296 };
int vertexIds761[] = { 750, 749, 294, 298 };
int vertexIds762[] = { 288, 747, 748, 292 };
int vertexIds763[] = { 749, 748, 290, 294 };
int vertexIds764[] = { 746, 282, 286, 747 };
int vertexIds765[] = { 747, 286, 290, 748 };
int vertexIds766[] = { 276, 282, 746, 745 };
int vertexIds767[] = { 284, 278, 745, 746 };
int vertexIds768[] = { 284, 746, 747, 288 };
int vertexIds769[] = { 744, 745, 278, 734 };
int vertexIds770[] = { 734, 733, 743, 744 };
int vertexIds771[] = { 745, 744, 280, 276 };
int vertexIds772[] = { 744, 743, 447, 280 };
int vertexIds773[] = { 741, 480, 449, 742 };
int vertexIds774[] = { 743, 733, 735, 742 };
int vertexIds775[] = { 484, 480, 741, 740 };
int vertexIds776[] = { 735, 736, 741, 742 };
int vertexIds777[] = { 738, 739, 740, 737 };
int vertexIds778[] = { 737, 740, 741, 736 };
int vertexIds779[] = { 740, 739, 481, 484 };
int vertexIds780[] = { 479, 483, 737, 736 };
int vertexIds781[] = { 482, 738, 737, 483 };
int vertexIds782[] = { 448, 457, 735, 733 };
int vertexIds783[] = { 479, 736, 735, 457 };
int vertexIds784[] = { 281, 448, 733, 734 };
int vertexIds785[] = { 49, 731, 732, 51 };
int vertexIds786[] = { 550, 55, 727, 726 };
int vertexIds787[] = { 726, 727, 725, 724 };
int vertexIds788[] = { 1088, 719, 718, 1090 };
int vertexIds789[] = { 1086, 712, 719, 1088 };
int vertexIds790[] = { 713, 715, 717, 718, 719, 719, 712 };
int vertexIds791[] = { 717, 708, 710, 718 };
int vertexIds792[] = { 718, 710, 1084, 1090 };
int vertexIds793[] = { 708, 717, 717, 715, 716, 126 };
int vertexIds794[] = { 715, 713, 714, 716 };
int vertexIds795[] = { 711, 712, 1086, 1085 };
int vertexIds796[] = { 709, 713, 712, 711 };
int vertexIds797[] = { 1072, 1073, 705, 704 };
int vertexIds798[] = { 705, 1073, 1074, 687 };
int vertexIds799[] = { 685, 703, 704, 705, 705, 687 };
int vertexIds800[] = { 683, 1075, 1072, 704 };
int vertexIds801[] = { 681, 683, 704, 703 };
int vertexIds802[] = { 681, 703, 701, 208 };
int vertexIds803[] = { 686, 701, 703, 685 };
int vertexIds804[] = { 697, 206, 255, 256, 212, 702 };
int vertexIds805[] = { 697, 702, 700, 699, 698 };
int vertexIds806[] = { 679, 695, 698, 699, 680 };
int vertexIds807[] = { 679, 680, 211, 205 };
int vertexIds808[] = { 204, 210, 696, 696, 693, 694 };
int vertexIds809[] = { 694, 693, 678, 677 };
int vertexIds810[] = { 692, 694, 677, 676 };
int vertexIds811[] = { 671, 204, 694, 692 };
int vertexIds812[] = { 682, 685, 687, 684 };
int vertexIds813[] = { 686, 685, 682, 207 };
int vertexIds814[] = { 677, 678, 209, 203 };
int vertexIds815[] = { 672, 528, 527, 407 };
int vertexIds816[] = { 659, 666, 667, 658 };
int vertexIds817[] = { 667, 668, 660, 658 };
int vertexIds818[] = { 1033, 1027, 662, 664 };
int vertexIds819[] = { 659, 658, 661, 664, 664, 662 };
int vertexIds820[] = { 187, 657, 656, 190 };
int vertexIds821[] = { 190, 656, 655, 654, 192 };
int vertexIds822[] = { 657, 644, 643, 656 };
int vertexIds823[] = { 654, 655, 653, 652 };
int vertexIds824[] = { 656, 643, 642, 655 };
int vertexIds825[] = { 655, 642, 641, 653 };
int vertexIds826[] = { 653, 641, 640, 651 };
int vertexIds827[] = { 649, 650, 648, 648, 647 };
int vertexIds828[] = { 648, 651, 640, 639 };
int vertexIds829[] = { 241, 454, 649, 649, 647, 645 };
int vertexIds830[] = { 645, 647, 638, 637 };
int vertexIds831[] = { 648, 639, 638, 647 };
int vertexIds832[] = { 646, 645, 637, 636 };
int vertexIds833[] = { 644, 188, 189, 643 };
int vertexIds834[] = { 643, 189, 191, 642 };
int vertexIds835[] = { 642, 191, 244, 641 };
int vertexIds836[] = { 641, 244, 193, 640 };
int vertexIds837[] = { 640, 193, 242, 639 };
int vertexIds838[] = { 639, 242, 453, 638 };
int vertexIds839[] = { 240, 196, 636, 637 };
int vertexIds840[] = { 638, 453, 240, 637 };
int vertexIds841[] = { 627, 625, 622, 624 };
int vertexIds842[] = { 613, 627, 624, 616 };
int vertexIds843[] = { 614, 628, 627, 613 };
int vertexIds844[] = { 623, 618, 616, 624 };
int vertexIds845[] = { 628, 626, 625, 627 };
int vertexIds846[] = { 617, 622, 625, 174 };
int vertexIds847[] = { 623, 624, 622, 621, 620 };
int vertexIds848[] = { 628, 630, 629, 626 };
int vertexIds849[] = { 629, 631, 233, 626 };
int vertexIds850[] = { 614, 632, 630, 628 };
int vertexIds851[] = { 233, 174, 625, 626 };
int vertexIds852[] = { 623, 620, 952, 954 };
int vertexIds853[] = { 952, 620, 621, 621, 619, 953 };
int vertexIds854[] = { 622, 617, 619, 621 };
int vertexIds855[] = { 175, 234, 614, 614, 613 };
int vertexIds856[] = { 606, 605, 604, 600, 602 };
int vertexIds857[] = { 599, 475, 609, 608 };
int vertexIds858[] = { 475, 597, 596, 611 };
int vertexIds859[] = { 609, 475, 611, 610 };
int vertexIds860[] = { 608, 609, 473, 469 };
int vertexIds861[] = { 610, 468, 473, 609 };
int vertexIds862[] = { 477, 607, 608, 469 };
int vertexIds863[] = { 963, 605, 601, 962 };
int vertexIds864[] = { 961, 600, 604, 964 };
int vertexIds865[] = { 594, 593, 592, 588, 589 };
int vertexIds866[] = { 587, 399, 593, 594 };
int vertexIds867[] = { 595, 101, 587, 594 };
int vertexIds868[] = { 589, 590, 595, 594 };
int vertexIds869[] = { 593, 399, 1332, 1331 };
int vertexIds870[] = { 1330, 592, 593, 1331 };
int vertexIds871[] = { 1329, 588, 592, 1330 };
int vertexIds872[] = { 979, 586, 585, 982 };
int vertexIds873[] = { 583, 585, 586, 582, 580 };
int vertexIds874[] = { 581, 77, 585, 583 };
int vertexIds875[] = { 580, 579, 584, 583 };
int vertexIds876[] = { 977, 582, 586, 979 };
int vertexIds877[] = { 982, 585, 77, 978 };
int vertexIds878[] = { 583, 584, 96, 581 };
int vertexIds879[] = { 572, 574, 578, 577, 575 };
int vertexIds880[] = { 573, 576, 578, 574 };
int vertexIds881[] = { 1007, 1008, 577, 578 };
int vertexIds882[] = { 576, 1009, 1007, 578 };
int vertexIds883[] = { 1008, 1011, 575, 577 };
int vertexIds884[] = { 561, 570, 570, 569, 568, 566, 565 };
int vertexIds885[] = { 999, 998, 566, 568, 568, 567 };
int vertexIds886[] = { 560, 564, 567, 568, 569 };
int vertexIds887[] = { 1000, 999, 567, 564 };
int vertexIds888[] = { 998, 1001, 565, 566 };
int vertexIds889[] = { 561, 565, 563, 559 };
int vertexIds890[] = { 539, 555, 552, 538 };
int vertexIds891[] = { 3, 2, 25, 26 };
int vertexIds892[] = { 22, 26, 25, 21 };
int vertexIds893[] = { 22, 21, 17, 18 };
int vertexIds894[] = { 18, 17, 13, 14 };
int vertexIds895[] = { 10, 14, 13, 9 };
int vertexIds896[] = { 6, 10, 9, 412 };
int vertexIds897[] = { 170, 166, 551, 394 };
int vertexIds898[] = { 543, 542, 129, 123 };
int vertexIds899[] = { 544, 545, 125, 133 };
int vertexIds900[] = { 97, 540, 541, 93 };
int vertexIds901[] = { 537, 1178, 410, 536 };
int vertexIds902[] = { 536, 220, 219, 537 };
int vertexIds903[] = { 137, 139, 534, 535 };
int vertexIds904[] = { 127, 532, 533, 531, 135 };
int vertexIds905[] = { 96, 428, 429, 77 };
int vertexIds906[] = { 486, 319, 320, 485 };
int vertexIds907[] = { 317, 315, 486, 485 };
int vertexIds908[] = { 343, 2, 3, 345 };
int vertexIds909[] = { 339, 343, 345, 341 };
int vertexIds910[] = { 335, 339, 341, 337 };
int vertexIds911[] = { 331, 335, 337, 333 };
int vertexIds912[] = { 327, 331, 333, 329 };
int vertexIds913[] = { 323, 327, 329, 325 };
int vertexIds914[] = { 319, 323, 325, 320 };
int vertexIds915[] = { 313, 311, 315, 317 };
int vertexIds916[] = { 309, 307, 311, 313 };
int vertexIds917[] = { 305, 303, 307, 309 };
int vertexIds918[] = { 301, 299, 303, 305 };
int vertexIds919[] = { 297, 295, 299, 301 };
int vertexIds920[] = { 293, 291, 295, 297 };
int vertexIds921[] = { 289, 287, 291, 293 };
int vertexIds922[] = { 285, 283, 287, 289 };
int vertexIds923[] = { 279, 277, 283, 285 };
int vertexIds924[] = { 281, 734, 277, 279 };
int vertexIds925[] = { 381, 357, 6, 412 };
int vertexIds926[] = { 380, 356, 357, 381 };
int vertexIds927[] = { 379, 355, 356, 380 };
int vertexIds928[] = { 370, 346, 347, 371 };
int vertexIds929[] = { 458, 346, 370, 460 };
int vertexIds930[] = { 803, 45, 458, 460 };
int vertexIds931[] = { 442, 441, 433, 435 };
int vertexIds932[] = { 437, 436, 434, 432 };
int vertexIds933[] = { 415, 1056, 122, 1082 };
int vertexIds934[] = { 226, 230, 229, 225 };
int vertexIds935[] = { 223, 85, 559, 224 };
int vertexIds936[] = { 91, 92, 83, 82 };
int vertexIds937[] = { 228, 223, 224, 227 };
int vertexIds938[] = { 232, 81, 80, 231 };
int vertexIds939[] = { 102, 76, 75, 104 };
int vertexIds940[] = { 100, 99, 74, 73 };
int vertexIds941[] = { 118, 112, 66, 65 };
int vertexIds942[] = { 198, 239, 238, 197 };
int vertexIds943[] = { 106, 70, 69, 105 };
int vertexIds944[] = { 120, 61, 60, 119 };
int vertexIds945[] = { 124, 131, 59, 58 };
int vertexIds946[] = { 268, 266, 39, 38 };
int vertexIds947[] = { 168, 36, 35, 172 };
int vertexIds948[] = { 185, 184, 53, 52 };

AttrPoly polys[] = {
    {   /* [0] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds0,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [1] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds1,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [2] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds2,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(1),
    },
    {   /* [3] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds3,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [4] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds4,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [5] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds5,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [6] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds6,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [7] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds7,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [8] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds8,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [9] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds9,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [10] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds10,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [11] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds11,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [12] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds12,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [13] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds13,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [14] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds14,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [15] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds15,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [16] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds16,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [17] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds17,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [18] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds18,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [19] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds19,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [20] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds20,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [21] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds21,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3) | 0x1,
    },
    {   /* [22] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds22,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [23] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds23,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [24] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds24,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [25] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds25,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [26] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds26,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [27] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds27,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [28] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds28,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [29] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds29,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [30] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds30,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [31] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds31,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [32] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds32,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [33] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds33,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [34] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds34,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [35] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds35,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [36] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds36,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [37] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds37,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [38] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds38,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [39] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds39,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [40] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds40,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [41] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds41,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [42] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds42,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [43] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds43,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [44] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds44,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [45] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds45,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [46] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds46,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [47] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds47,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [48] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds48,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [49] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds49,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [50] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds50,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [51] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds51,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(1),
    },
    {   /* [52] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds52,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [53] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds53,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [54] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds54,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [55] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds55,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [56] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds56,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(1),
    },
    {   /* [57] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds57,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [58] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds58,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [59] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds59,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [60] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds60,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [61] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds61,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [62] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds62,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [63] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds63,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [64] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds64,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [65] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds65,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [66] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds66,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [67] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds67,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [68] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds68,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [69] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds69,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [70] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds70,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [71] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds71,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [72] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds72,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [73] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds73,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [74] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds74,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [75] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds75,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [76] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds76,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [77] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds77,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [78] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds78,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [79] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds79,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [80] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds80,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [81] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds81,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [82] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds82,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [83] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds83,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [84] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds84,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [85] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds85,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [86] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds86,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [87] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds87,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [88] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds88,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [89] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds89,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [90] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds90,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [91] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds91,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [92] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds92,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [93] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds93,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [94] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds94,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [95] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds95,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [96] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds96,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [97] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds97,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [98] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds98,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [99] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds99,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [100] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds100,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [101] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds101,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [102] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds102,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [103] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds103,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [104] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds104,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [105] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds105,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [106] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds106,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [107] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds107,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [108] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds108,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [109] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds109,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [110] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds110,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [111] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds111,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [112] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds112,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [113] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds113,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [114] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds114,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [115] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds115,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [116] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds116,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [117] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds117,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [118] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds118,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [119] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds119,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [120] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds120,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [121] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds121,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [122] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds122,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [123] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds123,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [124] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds124,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [125] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds125,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [126] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds126,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [127] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds127,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [128] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds128,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [129] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds129,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [130] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds130,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [131] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds131,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [132] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds132,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [133] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds133,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [134] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds134,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [135] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds135,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [136] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds136,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [137] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds137,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [138] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds138,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [139] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds139,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [140] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds140,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [141] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds141,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [142] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds142,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [143] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds143,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [144] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds144,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [145] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds145,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [146] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds146,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [147] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds147,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [148] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds148,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [149] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds149,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [150] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds150,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [151] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds151,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [152] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds152,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [153] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds153,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [154] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds154,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [155] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds155,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [156] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds156,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [157] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds157,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [158] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds158,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [159] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds159,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [160] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds160,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [161] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds161,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [162] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds162,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [163] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds163,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [164] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds164,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(26),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [165] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds165,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [166] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds166,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [167] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds167,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(26),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [168] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds168,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [169] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds169,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [170] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds170,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [171] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds171,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [172] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds172,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [173] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds173,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [174] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds174,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [175] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds175,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [176] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds176,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [177] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds177,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [178] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds178,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [179] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds179,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [180] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds180,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [181] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds181,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [182] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds182,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [183] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds183,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(19),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [184] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds184,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [185] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds185,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [186] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds186,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(19),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [187] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds187,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(19),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [188] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds188,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(19),
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [189] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds189,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [190] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds190,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(19),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [191] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds191,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [192] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds192,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(19),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [193] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds193,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(19),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [194] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds194,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(19),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [195] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds195,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [196] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds196,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [197] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds197,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(30) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [198] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds198,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [199] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds199,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(30) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [200] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds200,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(30) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [201] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds201,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [202] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds202,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [203] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds203,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [204] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds204,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [205] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds205,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [206] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds206,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [207] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds207,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [208] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds208,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [209] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds209,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [210] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds210,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [211] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds211,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [212] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds212,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [213] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds213,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [214] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds214,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [215] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds215,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [216] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds216,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [217] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds217,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [218] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds218,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [219] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds219,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [220] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds220,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [221] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds221,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [222] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds222,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [223] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds223,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [224] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds224,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [225] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds225,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [226] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds226,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [227] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds227,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [228] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds228,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [229] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds229,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [230] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds230,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [231] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds231,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [232] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds232,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [233] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds233,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [234] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds234,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [235] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds235,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [236] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds236,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [237] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds237,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [238] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds238,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [239] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds239,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [240] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds240,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [241] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds241,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [242] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds242,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [243] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds243,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [244] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds244,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [245] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds245,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [246] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds246,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(52),
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [247] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds247,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(52),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [248] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds248,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(48),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [249] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds249,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(48),
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [250] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds250,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [251] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds251,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(46),
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [252] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds252,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [253] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds253,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(46),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [254] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds254,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(44),
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [255] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds255,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [256] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds256,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(44),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [257] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds257,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(67),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [258] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds258,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(67),
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [259] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds259,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [260] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds260,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [261] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds261,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [262] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds262,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(67),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [263] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds263,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(40),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(1) | 0x1,
    },
    {   /* [264] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds264,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(40),
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [265] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds265,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [266] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds266,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [267] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds267,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [268] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds268,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [269] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds269,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [270] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds270,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [271] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds271,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [272] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds272,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(32),
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [273] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds273,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [274] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds274,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(32),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [275] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds275,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(30),
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [276] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds276,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [277] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds277,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(30),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [278] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds278,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(24),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [279] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds279,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [280] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds280,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(24),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [281] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds281,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [282] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds282,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [283] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds283,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(63),
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [284] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds284,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [285] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds285,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [286] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds286,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(9),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [287] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds287,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [288] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds288,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(9),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [289] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds289,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(9),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [290] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds290,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(9),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [291] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds291,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [292] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds292,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [293] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds293,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [294] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds294,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [295] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds295,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [296] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds296,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [297] */
        /* vertexCount_0x00 */ 9,
        /* vertexIds_0x04   */ vertexIds297,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [298] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds298,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [299] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds299,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [300] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds300,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [301] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds301,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [302] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds302,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [303] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds303,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [304] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds304,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [305] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds305,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [306] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds306,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [307] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds307,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [308] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds308,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [309] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds309,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [310] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds310,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [311] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds311,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [312] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds312,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [313] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds313,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(52),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [314] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds314,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(52),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [315] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds315,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(52),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [316] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds316,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [317] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds317,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [318] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds318,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [319] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds319,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [320] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds320,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [321] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds321,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [322] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds322,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [323] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds323,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [324] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds324,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(54),
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [325] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds325,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [326] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds326,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [327] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds327,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [328] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds328,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [329] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds329,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(54),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [330] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds330,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(54),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [331] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds331,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(54),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [332] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds332,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(54),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [333] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds333,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [334] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds334,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [335] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds335,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [336] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds336,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(52),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [337] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds337,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(52),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [338] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds338,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [339] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds339,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [340] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds340,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(50),
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [341] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds341,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(50),
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [342] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds342,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [343] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds343,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [344] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds344,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [345] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds345,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [346] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds346,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [347] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds347,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [348] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds348,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(48),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [349] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds349,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(48),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [350] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds350,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [351] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds351,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(48),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [352] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds352,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [353] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds353,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [354] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds354,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [355] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds355,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [356] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds356,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(48),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [357] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds357,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [358] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds358,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [359] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds359,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [360] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds360,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(46),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [361] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds361,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(46),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [362] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds362,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [363] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds363,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(46),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [364] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds364,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(46),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [365] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds365,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [366] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds366,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [367] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds367,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(46),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [368] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds368,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [369] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds369,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [370] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds370,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_SIGNAL(44),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [371] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds371,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(44),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [372] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds372,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [373] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds373,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(44),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [374] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds374,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(44),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [375] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds375,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [376] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds376,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(44),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [377] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds377,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [378] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds378,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [379] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds379,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(67),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [380] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds380,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(67),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [381] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds381,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(67),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [382] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds382,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(67),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [383] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds383,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [384] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds384,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(67),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [385] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds385,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [386] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds386,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [387] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds387,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [388] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds388,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [389] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds389,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [390] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds390,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [391] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds391,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [392] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds392,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [393] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds393,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [394] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds394,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [395] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds395,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [396] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds396,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [397] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds397,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [398] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds398,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [399] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds399,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [400] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds400,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(1) | 0x1,
    },
    {   /* [401] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds401,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(1),
    },
    {   /* [402] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds402,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [403] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds403,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [404] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds404,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [405] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds405,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [406] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds406,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [407] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds407,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(40),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [408] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds408,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [409] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds409,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(38),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [410] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds410,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [411] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds411,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [412] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds412,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [413] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds413,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [414] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds414,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(36),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [415] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds415,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(36),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [416] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds416,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [417] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds417,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [418] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds418,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(36),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [419] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds419,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(36),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [420] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds420,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [421] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds421,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [422] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds422,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [423] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds423,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [424] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds424,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [425] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds425,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [426] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds426,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [427] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds427,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [428] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds428,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [429] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds429,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [430] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds430,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [431] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds431,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [432] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds432,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [433] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds433,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [434] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds434,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [435] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds435,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [436] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds436,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [437] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds437,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(34),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [438] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds438,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [439] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds439,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(34),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [440] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds440,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [441] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds441,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(34),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [442] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds442,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [443] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds443,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [444] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds444,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [445] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds445,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [446] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds446,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [447] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds447,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [448] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds448,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [449] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds449,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [450] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds450,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [451] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds451,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [452] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds452,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [453] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds453,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [454] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds454,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [455] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds455,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [456] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds456,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [457] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds457,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(32),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [458] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds458,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(32),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [459] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds459,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [460] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds460,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [461] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds461,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [462] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds462,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(32),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [463] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds463,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [464] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds464,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(32),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [465] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds465,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [466] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds466,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [467] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds467,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [468] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds468,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [469] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds469,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [470] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds470,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [471] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds471,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(30),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [472] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds472,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(30),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [473] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds473,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [474] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds474,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(30),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [475] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds475,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [476] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds476,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [477] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds477,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(30),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [478] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds478,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(30),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [479] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds479,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [480] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds480,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [481] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds481,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [482] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds482,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(28),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [483] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds483,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(28),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [484] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds484,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(28),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [485] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds485,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [486] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds486,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(28),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [487] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds487,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(28),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [488] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds488,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(28),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [489] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds489,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(28),
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [490] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds490,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [491] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds491,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [492] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds492,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(26),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [493] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds493,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [494] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds494,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(26),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [495] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds495,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(24),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [496] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds496,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(24),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [497] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds497,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [498] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds498,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [499] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds499,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(24),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [500] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds500,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(24),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [501] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds501,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(24),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [502] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds502,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [503] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds503,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [504] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds504,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(24),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [505] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds505,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(23),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [506] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds506,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(23),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [507] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds507,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [508] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds508,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [509] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds509,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [510] */
        /* vertexCount_0x00 */ 8,
        /* vertexIds_0x04   */ vertexIds510,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [511] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds511,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [512] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds512,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [513] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds513,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [514] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds514,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [515] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds515,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [516] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds516,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [517] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds517,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [518] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds518,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [519] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds519,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [520] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds520,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [521] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds521,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [522] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds522,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [523] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds523,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(23),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [524] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds524,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(21),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [525] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds525,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [526] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds526,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [527] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds527,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(21),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [528] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds528,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(21),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [529] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds529,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [530] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds530,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [531] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds531,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(21),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [532] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds532,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(21),
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [533] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds533,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(21),
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [534] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds534,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [535] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds535,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [536] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds536,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [537] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds537,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [538] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds538,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [539] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds539,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [540] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds540,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [541] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds541,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [542] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds542,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [543] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds543,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [544] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds544,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_SIGNAL(5),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [545] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds545,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [546] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds546,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [547] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds547,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(5),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [548] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds548,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(5),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [549] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds549,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [550] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds550,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(5),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [551] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds551,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [552] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds552,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(5),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [553] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds553,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(5),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [554] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds554,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(5),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [555] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds555,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(5),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [556] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds556,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [557] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds557,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [558] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds558,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [559] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds559,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(3),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [560] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds560,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [561] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds561,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(3),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [562] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds562,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [563] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds563,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(3),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [564] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds564,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(3),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [565] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds565,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [566] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds566,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(3),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [567] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds567,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(3),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [568] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds568,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(3),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [569] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds569,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [570] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds570,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(1),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [571] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds571,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [572] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds572,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [573] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds573,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(1),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [574] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds574,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(1),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [575] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds575,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(1),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [576] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds576,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [577] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds577,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(1),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [578] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds578,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [579] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds579,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_SIGNAL(7),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [580] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds580,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(7),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [581] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds581,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [582] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds582,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [583] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds583,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(7),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [584] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds584,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [585] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds585,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(7),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [586] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds586,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(7),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [587] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds587,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(7),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [588] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds588,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [589] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds589,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(7),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [590] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds590,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(7),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [591] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds591,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [592] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds592,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_SIGNAL(9),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [593] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds593,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [594] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds594,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(9),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [595] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds595,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(9),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [596] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds596,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [597] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds597,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [598] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds598,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [599] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds599,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [600] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds600,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(11),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [601] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds601,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(11),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [602] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds602,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [603] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds603,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(11),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [604] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds604,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(11),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [605] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds605,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(11),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [606] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds606,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [607] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds607,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(11),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [608] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds608,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT | ATTR_BUS_SIGNAL(11),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [609] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds609,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(63),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [610] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds610,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(63),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [611] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds611,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(63),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [612] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds612,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(63),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [613] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds613,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_TURN_RIGHT | ATTR_BUS_SIGNAL(63),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [614] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds614,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [615] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds615,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(63),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [616] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds616,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [617] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds617,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [618] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds618,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [619] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds619,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(63),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [620] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds620,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(15),
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [621] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds621,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(15),
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [622] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds622,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(15),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [623] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds623,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(15),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [624] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds624,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [625] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds625,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(15),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [626] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds626,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [627] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds627,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [628] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds628,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(15),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [629] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds629,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [630] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds630,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(15),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [631] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds631,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [632] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds632,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [633] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds633,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [634] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds634,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [635] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds635,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [636] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds636,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [637] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds637,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [638] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds638,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [639] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds639,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [640] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds640,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_SIGNAL(17),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [641] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds641,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [642] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds642,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [643] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds643,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [644] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds644,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [645] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds645,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [646] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds646,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [647] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds647,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [648] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds648,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [649] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds649,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [650] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds650,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [651] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds651,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [652] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds652,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [653] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds653,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [654] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds654,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [655] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds655,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [656] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds656,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(30) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [657] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds657,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [658] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds658,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [659] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds659,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [660] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds660,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [661] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds661,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [662] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds662,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [663] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds663,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [664] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds664,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [665] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds665,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [666] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds666,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [667] */
        /* vertexCount_0x00 */ 3,
        /* vertexIds_0x04   */ vertexIds667,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [668] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds668,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [669] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds669,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [670] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds670,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [671] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds671,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [672] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds672,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [673] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds673,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [674] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds674,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [675] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds675,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [676] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds676,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [677] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds677,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [678] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds678,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [679] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds679,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [680] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds680,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [681] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds681,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [682] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds682,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [683] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds683,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [684] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds684,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 14,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [685] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds685,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [686] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds686,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [687] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds687,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [688] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds688,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [689] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds689,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [690] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds690,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [691] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds691,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [692] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds692,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [693] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds693,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [694] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds694,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [695] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds695,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [696] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds696,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [697] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds697,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(1),
    },
    {   /* [698] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds698,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [699] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds699,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [700] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds700,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [701] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds701,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [702] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds702,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [703] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds703,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [704] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds704,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [705] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds705,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [706] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds706,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [707] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds707,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [708] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds708,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [709] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds709,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [710] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds710,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [711] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds711,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [712] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds712,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [713] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds713,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [714] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds714,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 0,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [715] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds715,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [716] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds716,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [717] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds717,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [718] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds718,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [719] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds719,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [720] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds720,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [721] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds721,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [722] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds722,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [723] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds723,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [724] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds724,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [725] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds725,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [726] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds726,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [727] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds727,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [728] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds728,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [729] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds729,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [730] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds730,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [731] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds731,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [732] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds732,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [733] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds733,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [734] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds734,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [735] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds735,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [736] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds736,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [737] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds737,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [738] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds738,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [739] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds739,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [740] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds740,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [741] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds741,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [742] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds742,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [743] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds743,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [744] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds744,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [745] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds745,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [746] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds746,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [747] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds747,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [748] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds748,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [749] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds749,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [750] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds750,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [751] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds751,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [752] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds752,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [753] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds753,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [754] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds754,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [755] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds755,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [756] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds756,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [757] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds757,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [758] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds758,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [759] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds759,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [760] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds760,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [761] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds761,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [762] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds762,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [763] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds763,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [764] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds764,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [765] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds765,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [766] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds766,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [767] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds767,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [768] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds768,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [769] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds769,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [770] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds770,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [771] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds771,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [772] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds772,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [773] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds773,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [774] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds774,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [775] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds775,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [776] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds776,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [777] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds777,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [778] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds778,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [779] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds779,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [780] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds780,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [781] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds781,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [782] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds782,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [783] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds783,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [784] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds784,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [785] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds785,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [786] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds786,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [787] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds787,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [788] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds788,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [789] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds789,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [790] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds790,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [791] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds791,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [792] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds792,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [793] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds793,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [794] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds794,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [795] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds795,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [796] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds796,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [797] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds797,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [798] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds798,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [799] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds799,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [800] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds800,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [801] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds801,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [802] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds802,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [803] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds803,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [804] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds804,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [805] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds805,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [806] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds806,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 15,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [807] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds807,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 7,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [808] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds808,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [809] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds809,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [810] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds810,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [811] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds811,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [812] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds812,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [813] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds813,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [814] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds814,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [815] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds815,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [816] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds816,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [817] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds817,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [818] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds818,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [819] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds819,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [820] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds820,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [821] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds821,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [822] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds822,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [823] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds823,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [824] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds824,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 2,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [825] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds825,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [826] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds826,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [827] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds827,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [828] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds828,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [829] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds829,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [830] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds830,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [831] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds831,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 4,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [832] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds832,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [833] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds833,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [834] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds834,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [835] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds835,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [836] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds836,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [837] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds837,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [838] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds838,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [839] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds839,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [840] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds840,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [841] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds841,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [842] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds842,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [843] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds843,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [844] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds844,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [845] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds845,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [846] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds846,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [847] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds847,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [848] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds848,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [849] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds849,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [850] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds850,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [851] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds851,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [852] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds852,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [853] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds853,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [854] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds854,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [855] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds855,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [856] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds856,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [857] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds857,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [858] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds858,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(3) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [859] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds859,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [860] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds860,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [861] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds861,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(3),
    },
    {   /* [862] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds862,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [863] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds863,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_LEFT,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [864] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds864,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [865] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds865,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [866] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds866,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [867] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds867,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [868] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds868,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [869] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds869,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [870] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds870,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [871] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds871,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [872] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds872,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [873] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds873,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [874] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds874,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [875] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds875,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [876] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds876,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [877] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds877,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [878] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds878,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [879] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds879,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [880] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds880,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [881] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds881,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [882] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds882,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [883] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds883,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [884] */
        /* vertexCount_0x00 */ 7,
        /* vertexIds_0x04   */ vertexIds884,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [885] */
        /* vertexCount_0x00 */ 6,
        /* vertexIds_0x04   */ vertexIds885,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2) | 0x1,
    },
    {   /* [886] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds886,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [887] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds887,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MINOR | ATTR_BUS_NO_LANE_CHANGE,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [888] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds888,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_NO_LANE_CHANGE | ATTR_BUS_TURN_RIGHT,
        /* attr1_0x0c       */ 9,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(2) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [889] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds889,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 1,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [890] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds890,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [891] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds891,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [892] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds892,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [893] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds893,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [894] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds894,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [895] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds895,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [896] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds896,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [897] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds897,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40),
        /* attr1_0x0c       */ 3,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [898] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds898,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [899] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds899,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [900] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds900,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [901] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds901,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [902] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds902,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [903] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds903,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [904] */
        /* vertexCount_0x00 */ 5,
        /* vertexIds_0x04   */ vertexIds904,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ ATTR_BUS_CONCAVE,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [905] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds905,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60),
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1) | ATTR_BUS_LANE_COUNT(2),
    },
    {   /* [906] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds906,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [907] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds907,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [908] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds908,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [909] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds909,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [910] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds910,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [911] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds911,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [912] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds912,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [913] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds913,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [914] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds914,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [915] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds915,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [916] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds916,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 13,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [917] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds917,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [918] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds918,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [919] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds919,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [920] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds920,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [921] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds921,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [922] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds922,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [923] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds923,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [924] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds924,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 10,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [925] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds925,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [926] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds926,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 11,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [927] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds927,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 12,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [928] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds928,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [929] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds929,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [930] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds930,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(50) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 8,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [931] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds931,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [932] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds932,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [933] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds933,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(40) | ATTR_BUS_OFF_COURSE_MINOR,
        /* attr1_0x0c       */ 5,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [934] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds934,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [935] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds935,
        /* attr0_0x08       */ ATTR_BUS_SPEED_LIMIT(60) | ATTR_BUS_OFF_COURSE_MEDIUM,
        /* attr1_0x0c       */ 6,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [936] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds936,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [937] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds937,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [938] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds938,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [939] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds939,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [940] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds940,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [941] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds941,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [942] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds942,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [943] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds943,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [944] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds944,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [945] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds945,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [946] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds946,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [947] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds947,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
    {   /* [948] */
        /* vertexCount_0x00 */ 4,
        /* vertexIds_0x04   */ vertexIds948,
        /* attr0_0x08       */ ATTR_BUS_OFF_COURSE_SEVERE,
        /* attr1_0x0c       */ ATTR_BUS_NO_HEADING,
        /* attr2_0x10       */ 0,
        /* attr3_0x14       */ ATTR_BUS_LANE(1),
    },
};
