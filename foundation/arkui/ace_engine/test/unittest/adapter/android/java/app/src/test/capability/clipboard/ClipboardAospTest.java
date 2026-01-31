package ohos.ace.adapter.capability.clipboard;

import android.content.ClipData;
import android.content.ClipboardManager;
import android.content.Context;

import org.junit.Before;
import org.junit.Test;
import org.junit.runner.RunWith;
import org.mockito.ArgumentCaptor;
import org.mockito.Captor;
import org.mockito.Mock;
import org.mockito.MockedStatic;
import org.mockito.junit.MockitoJUnitRunner;
import org.robolectric.annotation.Config;

import static org.junit.Assert.*;
import static org.mockito.ArgumentMatchers.*;
import static org.mockito.Mockito.*;

import ohos.ace.adapter.ALog;

/**
 * ClipboardAosp UnitTest
 */
@RunWith(MockitoJUnitRunner.class)
@Config(sdk = { 28 })
public class ClipboardAospTest {

    @Mock
    private Context mockContext;

    @Mock
    private ClipboardManager mockClipboardManager;

    @Mock
    private ClipData mockClipData;

    @Mock
    private ClipData.Item mockClipItem;

    @Captor
    private ArgumentCaptor<ClipData> clipDataCaptor;

    private ClipboardAosp clipboardAosp;

    // create class for unittest, override nativeInit()
    private ClipboardAosp createTestClipboardAosp(Context context) {
        return new ClipboardAosp(context) {
            @Override
            protected void nativeInit() {
                // avoid call JNI method
                System.out.println("Mocked nativeInit called");
            }
        };
    }

    @Before
    public void setUp() {
        // initialize ArgumentCaptor
        clipDataCaptor = ArgumentCaptor.forClass(ClipData.class);
    }

    @Test
    public void testConstructor_WithValidContext_InitializesSuccessfully() {
        // 准备
        try (MockedStatic<ALog> mockedLog = mockStatic(ALog.class)) {
            // execute
            clipboardAosp = createTestClipboardAosp(mockContext);

            // verify
            mockedLog.verifyNoInteractions();

            // assert
            assertNotNull("ClipboardAosp should not be null", clipboardAosp);
        }
    }

    @Test
    public void testGetData_WhenClipboardHasText_ReturnsText() {
        String expectedText = "test text";

        // set mock behavior
        when(mockContext.getSystemService(Context.CLIPBOARD_SERVICE))
                .thenReturn(mockClipboardManager);

        when(mockClipboardManager.getPrimaryClip()).thenReturn(mockClipData);
        when(mockClipData.getItemCount()).thenReturn(1);
        when(mockClipData.getItemAt(0)).thenReturn(mockClipItem);
        when(mockClipItem.getText()).thenReturn(expectedText);

        // create test instance
        clipboardAosp = createTestClipboardAosp(mockContext);

        String result = clipboardAosp.getData();

        assertEquals("Returned text should match expected", expectedText, result);
        verify(mockClipboardManager, times(1)).getPrimaryClip();
        verify(mockClipData, times(1)).getItemCount();
        verify(mockClipData, times(1)).getItemAt(0);
        verify(mockClipItem, times(1)).getText();
    }

    @Test
    public void testGetData_WhenClipboardEmpty_ReturnsEmptyString() {
        when(mockContext.getSystemService(Context.CLIPBOARD_SERVICE))
                .thenReturn(mockClipboardManager);

        when(mockClipboardManager.getPrimaryClip()).thenReturn(null);

        clipboardAosp = createTestClipboardAosp(mockContext);

        String result = clipboardAosp.getData();

        assertEquals("Should return empty string when clipboard is empty", "", result);
        verify(mockClipboardManager, times(1)).getPrimaryClip();
    }

    @Test
    public void testSetData_WithValidText_SetsClipboardData() {
        String testData = "test clipboard data";

        when(mockContext.getSystemService(Context.CLIPBOARD_SERVICE))
                .thenReturn(mockClipboardManager);

        // simulate ClipData.newPlainText
        try (MockedStatic<ClipData> mockedClipData = mockStatic(ClipData.class)) {
            // create a mock ClipData object
            ClipData mockClipData = mock(ClipData.class);

            mockedClipData.when(() -> ClipData.newPlainText(any(), eq(testData)))
                    .thenReturn(mockClipData);

            clipboardAosp = createTestClipboardAosp(mockContext);

            clipboardAosp.setData(testData);

            verify(mockClipboardManager, times(1)).setPrimaryClip(mockClipData);

            mockedClipData.verify(() -> ClipData.newPlainText(null, testData));
        }
    }

    @Test
    public void testSetData_WithNullData_SetsClipboard() {
        when(mockContext.getSystemService(Context.CLIPBOARD_SERVICE))
                .thenReturn(mockClipboardManager);

        clipboardAosp = createTestClipboardAosp(mockContext);

        // param is null
        clipboardAosp.setData(null);

        verify(mockClipboardManager, times(1)).setPrimaryClip((ClipData) isNull());
    }

    @Test
    public void testSetData_WithEmptyString_SetsClipboard() {
        when(mockContext.getSystemService(Context.CLIPBOARD_SERVICE))
                .thenReturn(mockClipboardManager);

        clipboardAosp = createTestClipboardAosp(mockContext);

        clipboardAosp.setData("");

        verify(mockClipboardManager, times(1)).setPrimaryClip((ClipData) isNull());
    }

    @Test
    public void testHasData_WhenClipboardHasPrimaryClip_ReturnsTrue() {
        when(mockContext.getSystemService(Context.CLIPBOARD_SERVICE))
                .thenReturn(mockClipboardManager);

        when(mockClipboardManager.hasPrimaryClip()).thenReturn(true);

        clipboardAosp = createTestClipboardAosp(mockContext);

        boolean result = clipboardAosp.hasData();

        assertTrue("Should return true when clipboard has data", result);
        verify(mockClipboardManager, times(1)).hasPrimaryClip();
    }

    @Test
    public void testHasData_WhenClipboardHasNoPrimaryClip_ReturnsFalse() {
        when(mockContext.getSystemService(Context.CLIPBOARD_SERVICE))
                .thenReturn(mockClipboardManager);

        when(mockClipboardManager.hasPrimaryClip()).thenReturn(false);

        clipboardAosp = createTestClipboardAosp(mockContext);

        boolean result = clipboardAosp.hasData();

        assertFalse("Should return false when clipboard has no data", result);
        verify(mockClipboardManager, times(1)).hasPrimaryClip();
    }

    @Test
    public void testClear_RemovesClipboardData() {
        when(mockContext.getSystemService(Context.CLIPBOARD_SERVICE))
                .thenReturn(mockClipboardManager);

        clipboardAosp = createTestClipboardAosp(mockContext);

        clipboardAosp.clear();

        verify(mockClipboardManager, times(1)).setPrimaryClip((ClipData) isNull());
    }

    @Test
    public void testConstructor_WhenClipboardServiceUnavailable_LogsError() {
        // simulate getSystemService, return non-ClipboardManager
        when(mockContext.getSystemService(Context.CLIPBOARD_SERVICE))
                .thenReturn(new Object());

        try (MockedStatic<ALog> mockedLog = mockStatic(ALog.class)) {
            // create instance（ClipboardManager will not be initialized here!）
            clipboardAosp = createTestClipboardAosp(mockContext);

            // initClipManager will be called when getData/setData/hasData/clear is called

            // call initClipManager
            String result = clipboardAosp.getData();

            // record errorlog
            mockedLog.verify(() -> ALog.e(eq("ClipboardPlugin"), eq("unable to get clipboard service")),
                    times(1));

            // return ""
            assertEquals("Should return empty string when clipboard service unavailable", "", result);

        } catch (Exception e) {
            fail("Exception should not be thrown: " + e.getMessage());
        }
    }

    @Test
    public void testConstructor_WithNullContext_LogsError() {
        try (MockedStatic<ALog> mockedLog = mockStatic(ALog.class)) {
            clipboardAosp = createTestClipboardAosp(null);

            // call initClipManager
            String result = clipboardAosp.getData();

            mockedLog.verify(() -> ALog.e(eq("ClipboardPlugin"), eq("context is null")),
                    times(1));

            assertEquals("Should return empty string when context is null", "", result);

        } catch (Exception e) {
            fail("Exception should not be thrown: " + e.getMessage());
        }
    }

    @Test
    public void testMultipleOperations_WithValidContext() {
        String testData = "test data";

        when(mockContext.getSystemService(Context.CLIPBOARD_SERVICE))
                .thenReturn(mockClipboardManager);

        when(mockClipboardManager.getPrimaryClip()).thenReturn(mockClipData);
        when(mockClipData.getItemCount()).thenReturn(1);
        when(mockClipData.getItemAt(0)).thenReturn(mockClipItem);
        when(mockClipItem.getText()).thenReturn(testData);
        when(mockClipboardManager.hasPrimaryClip()).thenReturn(true);

        clipboardAosp = createTestClipboardAosp(mockContext);

        // test list
        // 1. set data
        clipboardAosp.setData(testData);
        verify(mockClipboardManager, times(1)).setPrimaryClip((ClipData) isNull());

        // 2. check has data
        assertTrue(clipboardAosp.hasData());
        verify(mockClipboardManager, times(1)).hasPrimaryClip();

        // 3. get data
        String result = clipboardAosp.getData();
        assertEquals(testData, result);
        verify(mockClipboardManager, times(1)).getPrimaryClip();

        // 4. clear data
        clipboardAosp.clear();
        verify(mockClipboardManager, times(2)).setPrimaryClip(nullable(ClipData.class)); // setData once & clear once

        // 5. check has data again
        when(mockClipboardManager.hasPrimaryClip()).thenReturn(false);
        assertFalse(clipboardAosp.hasData());
        verify(mockClipboardManager, times(2)).hasPrimaryClip();
    }
}